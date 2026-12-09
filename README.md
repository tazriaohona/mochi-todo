# Mochi To-Do List and Alarm Reminder System

A beginner C programming project with a web interface. All task logic
(tasks, alarms, points) is written in C, using only printf, scanf, if,
loops, arrays, functions, structures and strings: no files and no pointers.
The web page shows the screens, keeps the saved tasks in the browser, plays
the alarm sound and animates Mochi the cat.

**Try it online:** <https://tazriaohona.github.io/mochi-todo/>

![The nine screens of Mochi To-Do](preview.png)

## Contents

1. [Features](#features)
2. [The screens](#the-screens)
3. [How to run it](#how-to-run-it)
4. [How it works](#how-it-works): [system design](#system-design),
   [how a task is added](#how-a-task-is-added),
   [how points are counted](#how-points-are-counted)
5. [Project files](#project-files)
6. [Questions and answers](#questions-and-answers)
7. [Limits and ideas for later](#limits-and-ideas-for-later)

## Features

| Feature | What it does |
| --- | --- |
| Tasks | Add, complete and delete tasks, each with a date and an alarm time |
| Alarm | Rings with the task name when its time comes |
| Daily routine | Daily tasks come back every day |
| Points | **+5** for a completed task, **-3** for a failed task (not done when its day is over) |
| Celebration | Every time the points reach 50, 100, 150 ... |
| Calendar, notes, notifications | See tasks by day, search them, and see what is coming up or was missed |
| Mochi the cat | Bounces, blinks, tilts its head, talks, cheers you on, and droops its ears when a task is missed |
| Animations | Ringing bell with a swinging clapper, floating +5 / -3, counting numbers, shining points bar, confetti |

## The screens

| # | Screen | What it does |
| --- | --- | --- |
| 1 | Welcome | Get Started, or Login to tell Mochi your name |
| 2 | Home | Greeting, today's overview, buttons for Calendar / Notes / Routine |
| 3 | Calendar | Month view; days with tasks are bold with a dot |
| 4 | Add Task | Date, task name, alarm time, Daily Reminder |
| 5 | Notes | All tasks with search; tap a task to mark it done or delete it |
| 6 | Notifications | Upcoming tasks, alarms that rang, missed and completed tasks |
| 7 | Alarm | Rings with the task name; OK closes it |
| 8 | My Routine | Daily tasks, today's points, total points bar |
| 9 | Celebration | Shown every time the points reach a multiple of 50 |

## How to run it

### Option 1: online

Open <https://tazriaohona.github.io/mochi-todo/>. Nothing to install. Your
tasks are saved in your own browser.

### Option 2: on your computer (Windows + XAMPP)

You need GCC (for example MinGW), XAMPP and a web browser.

1. Open a terminal in this folder and compile the C program:
   ```
   gcc todo.c -o todo.exe
   ```
2. Copy `todo.exe` into `C:\xampp\cgi-bin\`
3. Create the folder `C:\xampp\htdocs\todo\` and copy `index.html` into it.
4. Start Apache in the XAMPP Control Panel.
5. Open <https://tazriaohona.github.io/mochi-todo/> in the browser.
6. Press **Get Started**. Turn on **Alarm sound** in Settings (browsers only
   allow sound after you click something).
7. Open the Calendar, press **+**, choose the alarm time "(in 1 min)", save
   and wait. The alarm appears within about 5 seconds of the chosen minute.

If the page shows "Can't reach the C backend", then Apache is not running,
`todo.exe` is not in `C:\xampp\cgi-bin\`, or the page was opened as a file
instead of through `http://localhost/todo/`.

### Option 3: test the C program without a browser

Make a text file `add.txt` with these lines: today's date, the time now,
`0 0` (no points and no saved tasks yet), then the action and its values:

```
2026-12-18
18:30
0 0
add
Read Book
2026-12-18
19:00
0
```

Then, in Command Prompt inside `cgi-bin`:

```
todo.exe < add.txt
```

## How it works

### System design

**On your computer (XAMPP):**

```mermaid
flowchart LR
    U(["User"]) <--> P["index.html<br/>in the browser<br/>screens, Mochi, sound"]
    P <-- "lines of text /<br/>plain text answer" --> A["Apache<br/>web server<br/>CGI"]
    A <-- "input (scanf) /<br/>output (printf)" --> C["todo.exe<br/>compiled from<br/>todo.c"]
    P <-- "keeps the points<br/>and tasks" --> L[("browser storage<br/>points + tasks")]
```

**Online (GitHub Pages):** there is no Apache, so GitHub Actions compiles the
same `todo.c` to WebAssembly and it runs inside the browser.

```mermaid
flowchart LR
    G["GitHub Actions<br/>1: test todo.c with gcc<br/>2: build todo.wasm<br/>3: publish"] --> S["GitHub Pages"]
    S -- "downloads<br/>index.html + todo.wasm" --> P
    subgraph B["Your browser"]
        P["index.html"] <-- "lines of text /<br/>printed answer" --> W["todo.wasm<br/>same todo.c"]
        P <-- "keeps the points<br/>and tasks" --> L[("browser storage<br/>points + tasks")]
    end
```

For every click (and every 5 seconds, to check alarms), the page sends a few
lines of text and the C program runs once from the start: it reads the date,
the time and the saved tasks, does the action, and prints the new list. The
page keeps that list and sends it again next time, so the C program does not
need a file.

### What the page sends

One value per line, in this order:

1. today's date, e.g. `2026-12-18`
2. the time now, e.g. `18:30`
3. the saved points and how many tasks follow, e.g. `5 1`
4. the saved tasks, one per line (`done reminded daily failed date time name`)
5. the action and its values:

| Action | Lines sent |
| --- | --- |
| add | `add`, task name, date (`2026-12-18`), time (`19:00`), daily (`1` or `0`) |
| complete | `complete`, task number |
| delete | `delete`, task number |
| list | `list` |

### How a task is added

What happens, in order, when you press **Save** on the Add Task screen:

```mermaid
sequenceDiagram
    actor U as User
    participant P as index.html
    participant A as Apache (CGI)
    participant C as todo.exe
    participant S as browser storage
    U->>P: types Read Book, picks a date and time, presses Save
    P->>S: read the saved points and tasks
    P->>A: date, time, saved tasks, then add / Read Book / 2026-12-18 / 19:00 / 0
    A->>C: starts todo.exe, the lines go to its input
    C->>C: scanf reads the date, time and saved tasks (steps 1 and 2)
    C->>C: check the date and time, then addTask() (step 5)
    C-->>A: prints OK, the points and one line per task (step 7)
    A-->>P: plain text answer
    P->>S: keep the new points and tasks
    P-->>U: the task appears and Mochi says Got it!
```

The checks inside the C program (step 5):

```mermaid
flowchart TD
    S(["action is add"]) --> R["scanf reads the name, date, time and daily"]
    R --> Q1{"date has 10 characters<br/>and time has 5?"}
    Q1 -- No --> E1["ERROR Please choose a date and time."]
    Q1 -- Yes --> Q2{"date is before today?"}
    Q2 -- Yes --> E2["ERROR Please choose today or a later date."]
    Q2 -- No --> Q3{"count is 100?"}
    Q3 -- Yes --> E3["ERROR The list is full (100 tasks)."]
    Q3 -- No --> ADD["addTask()<br/>copy name, date, time, daily into tasks[count]<br/>done = 0, reminded = 0, failed = 0<br/>count = count + 1"]
    ADD --> OUT["print OK or the ERROR, then the whole list"]
    E1 --> OUT
    E2 --> OUT
    E3 --> OUT
```

### How points are counted

Points change in two places: step 3 (failed tasks, checked on every run) and
step 5 (completing a task).

```mermaid
flowchart TD
    START(["todo.exe runs"]) --> LOOP["step 3: look at every task"]
    LOOP --> F1{"not done, not failed<br/>and its date is before today?"}
    F1 -- Yes --> F2["failed = 1<br/>points = points - 3<br/>missed = missed + 1"]
    F1 -- No --> Z0{"points below 0?"}
    F2 --> Z0
    Z0 -- Yes --> Z1["points = 0"]
    Z0 -- No --> ACT{"step 5: action is complete?"}
    Z1 --> ACT
    ACT -- No --> END
    ACT -- Yes --> N{"task number is valid?"}
    N -- No --> NE["ERROR Task not found."] --> END
    N -- Yes --> T1{"task has failed?"}
    T1 -- Yes --> TE["ERROR Too late, this task was missed."] --> END
    T1 -- No --> T2{"task is already done?"}
    T2 -- Yes --> END
    T2 -- No --> DONE["completeTask()<br/>done = 1<br/>points = points + 5"]
    DONE --> G{"points is a multiple of 50?<br/>points % 50 == 0"}
    G -- Yes --> CEL["celebrate = 1<br/>the page shows the celebration"]
    G -- No --> END
    CEL --> END["step 7: print points, celebrate, missed<br/>(the page keeps the points)"]
```

| Event | Points | Where in `todo.c` |
| --- | --- | --- |
| A task is completed | + 5 | `completeTask()` |
| A task's day ends and it is not done | - 3 (only once per task) | Step 3 |
| Points would go below 0 | set back to 0 | Step 3 |
| Points reach 50, 100, 150 ... | celebration | `completeTask()` returns 1 |

**Example:** you have 45 points. You complete a task: 45 + 5 = **50**, and the
celebration shows. The next day one task from yesterday was not done:
50 - 3 = **47**, and the page shows "Missed 1 task: -3 points".

### The 7 steps in `main()`

| Step | What happens | C used |
| --- | --- | --- |
| 1 | Read today's date and the time now (sent by the page) | `scanf` |
| 2 | Read the saved points and tasks (sent by the page) | `scanf`, for loop |
| 3 | Failed tasks: not done and the day is over → `failed = 1`, points - 3 | for loop, if, `strcmp` |
| 4 | Daily tasks from an earlier day move to today, pending again | for loop, if, `strcpy` |
| 5 | Read the action and do it (add / complete / delete / list) | `scanf`, if / else if, functions |
| 6 | Alarm check: which tasks ring now | for loop, if, `strcmp` |
| 7 | Print the answer; the page keeps it for next time | `printf`, for loop |

### What the program prints

```
OK                                     (or: ERROR Task not found.)
47 0 1                                 points celebrate missed
0 1 1 0 0 2026-12-18 19:00 Read Book   one line per task:
                                       done reminded daily failed ring date time name
```

### The saved data

The page keeps it in the browser's storage and sends it with every request.
The first line is the points, then one task per line
(`done reminded daily failed date time name`):

```
47
0 0 1 0 2026-12-18 19:00 Read Book
```

### Main parts of `todo.c`

| Part | What it does |
| --- | --- |
| `struct Task` | One task: name, date, time, done, reminded, daily, failed |
| `tasks[100]` | Array of up to 100 tasks; `count` = how many are used |
| `points` | The reward points |
| `addTask()` | Copies the new task into `tasks[count]`, then `count++` |
| `deleteTask()` | Moves every later task one place left, then `count--` |
| `completeTask()` | `done = 1`, points + 5; returns 1 at 50, 100, ... |
| `main()` | The 7 steps above |

### Online version (GitHub Pages)

GitHub Pages can only host files; it cannot run a program the way Apache
does (see the second system design diagram). So on every push, GitHub Actions:

1. compiles `todo.c` with gcc and runs tests on it (add, complete, failed
   task, daily task, alarm, celebration, delete). Pull requests are tested
   the same way before they are merged;
2. compiles the same `todo.c` to WebAssembly with Emscripten, so a browser
   can run it;
3. puts the page online.

The online page runs the C program once per request, just like Apache, and
keeps the points and tasks in the browser's storage.

## Project files

| File | What it is |
| --- | --- |
| `todo.c` | The C program: tasks, points, daily routine, alarm check |
| `index.html` | The web page: 9 screens, Mochi, sounds and animations |
| `preview.png` | Picture of all the screens |
| `.github/workflows/pages.yml` | Tests `todo.c` and puts the app on GitHub Pages |

## Questions and answers

### C basics

| Question | Answer | Where in `todo.c` |
| --- | --- | --- |
| What is a structure and why use one? | A structure groups different kinds of data under one name. One task has text (name, date, time) and numbers (done, reminded, daily, failed), so `struct Task` keeps them together. | `struct Task` at the top |
| Why an array of structures? | To store many tasks. `tasks[i]` is task number i, and `count` says how many places are used. | `struct Task tasks[100];` |
| Why are `tasks`, `count` and `points` global? | `main()` and all three functions use them, so they do not have to be passed around. | Below `struct Task` |
| Where is a for loop used? | Reading the saved tasks, failed tasks, daily tasks, alarm check, printing (steps 2, 3, 4, 6, 7) and shifting tasks in `deleteTask()`. | Steps 2, 3, 4, 6, 7 |
| How does the program know how many saved tasks to read? | The page sends the number first (`5 1` means 5 points and 1 task), so a for loop reads exactly that many lines. More than 100 is cut to 100, the size of the array. | Step 2 |
| Where is if / else if used? | Choosing the action (add, complete, delete) and checking the input: wrong date or time, date in the past, full list, unknown task, missed task. | Steps 3 to 6 |
| Which functions are there and why? | `addTask()`, `deleteTask()` and `completeTask()`. Each does one job, so it is easy to read and explain. The rest is in `main()` as numbered steps. | Above `main()` |
| What does `void` mean? | The function does its job but returns nothing, like `addTask()` and `deleteTask()`. | `void addTask(...)` |
| Why does `completeTask()` return an `int`? | It returns 1 when the points reach 50, 100, 150 ... (time to celebrate), otherwise 0. | `completeTask()` |
| What does `%` do in `points % 50 == 0`? | `%` gives the remainder. A remainder of 0 means the points are a multiple of 50. | `completeTask()` |
| How is text stored in C? | As an array of characters, for example `char name[300]`. 300 leaves room for long names and letters from other languages. | `struct Task` |
| Which string functions are used? | `strcpy` copies text, `strcmp` compares text, `strlen` counts characters. | Steps 3 to 6 |
| What does `strcmp` return? | A number below 0 if the first text comes first, 0 if they are equal, above 0 if it comes after. | Steps 3, 4, 6 |
| Why can `strcmp` compare dates and times? | They are written with the biggest part first (`2026-12-18`, `19:00`), so text order is the same as time order. | Steps 3, 4, 6 |
| What does `scanf(" %299[^\n]", taskName)` do? | Reads a whole line, spaces included. The space at the start skips the Enter left from before, and 299 stops the name from being longer than the array. | Steps 2 and 5 |
| Why does `scanf` need `&` for numbers but not for text? | `scanf("%d", &points)` must be told where `points` is, so it gets `&`. A text like `today` is a char array, and an array name already says where it is, so `scanf("%10s", today)` needs no `&`. | Steps 1, 2 and 5 |
| Why is there no file? | The page keeps the points and tasks and sends them with every request, and the program prints the new list back. So the program only needs `scanf` and `printf`. | Steps 2 and 7 |
| How does the program get the current time? | The page sends today's date and the time now as the first two lines, e.g. `2026-12-18` and `19:00`. | Step 1 |

### How the program works

| Question | Answer | Where in `todo.c` |
| --- | --- | --- |
| How is a task added? | The date and time are checked (right length, not before today, list not full). Then `addTask()` copies the task into `tasks[count]` and adds 1 to `count`. | Step 5, `addTask()` |
| How does delete work? | Every task after the deleted one moves one place left, then `count` goes down by 1. Deleting B from A, B, C gives A, C. | `deleteTask()` |
| How does completing a task work? | `done` becomes 1 and 5 points are added, but only if the task is not already done and has not failed. | Step 5, `completeTask()` |
| How does the alarm work? | A task rings when it is for today, not done, not failed, has not rung yet, and the time now is the same as or later than its time. Then `reminded = 1`, so it rings only once. | Step 6 |
| What is a failed task? | A task that is still not done when its day is over. It gets `failed = 1` and costs 3 points, only once. | Step 3 |
| Why can a failed task not be completed later? | Otherwise you could miss a task and still get its 5 points back. | Step 5 |
| Why do points never go below 0? | Negative points would be confusing, so after the penalty the program sets them back to 0. | Step 3 |
| How do daily tasks work? | A daily task from an earlier day gets today's date and becomes pending again, with the same alarm time. | Step 4 |
| Why does step 3 come before step 4? | So a daily task that was missed yesterday is first counted as failed (-3), and only then moved to today. | Steps 3 and 4 |
| Why can you not add a task for a past day? | It would fail at once and cost 3 points. | Step 5 |
| How do tasks stay after the page is closed? | The page keeps the last list the program printed in the browser's storage and sends it back on the next run. | Steps 2 and 7 |
| What happens on the very first run? | Nothing is saved yet, so the page sends `0 0` (0 points, 0 tasks) and the list starts empty. | Step 2 |
| How many tasks can be stored? | 100, the size of the array. When it is full, the program answers "The list is full". | Step 5 |
| Why is the task number checked? | A wrong number would read outside the array. Numbers below 0 or not below `count` get "Task not found". | Step 5 |

### The web part

| Question | Answer |
| --- | --- |
| How does the HTML page talk to the C program? | JavaScript sends lines of text. Apache runs `todo.exe` with those lines as its input, and sends back what the program prints. This is called CGI. |
| What is CGI? | A simple way for a web server to run a program: one run per request, the request goes to the program's input, and the program's output goes back to the browser. |
| Why does the program print `Content-Type` first? | CGI needs a header that says what kind of answer follows. The empty line after it ends the header. |
| Why plain text and not JSON? | Plain text is easy to print with `printf`: one line for the result, one for the points, one per task. |
| Why does the page ask every 5 seconds? | The C program only runs when asked, so it cannot call the page by itself. The page asks every 5 seconds, and the C program says which alarms ring. |
| Why is JavaScript needed? | To send requests, show the screens, play the alarm sound and animate Mochi. The task logic is in C. |
| Is the login real? | No. It only remembers your name in the browser so Mochi can greet you. |
| How does it work on GitHub Pages without Apache? | The same `todo.c` is compiled to WebAssembly, which browsers can run. The page runs it once per request, like CGI, and keeps the points and tasks in the browser's storage. |
| Where are my tasks saved? | In your own browser, online and with XAMPP. Other people cannot see them, and clearing the browser data deletes them. |
| Why does the page send the date and time? | So the C program needs only `scanf` to know the date and time, the same way it gets everything else. |

## Limits and ideas for later

| Limit (to keep the project simple) | Idea for later |
| --- | --- |
| One user, at most 100 tasks, kept in the browser instead of a database | A database and user accounts |
| The page must stay open for alarms, and sound must be allowed once | Browser notifications that work in the background |
| Tasks cannot be edited, only deleted and added again | An Edit button |
| If the app is not used for several days, a missed daily task costs 3 points only once | Count one penalty for every missed day |
