# Mochi To-Do List and Alarm Reminder System

A beginner C programming project with a web interface. The task logic is
written in C. The web page (HTML, CSS, JavaScript) only shows the screens,
plays the alarm sound and animates Mochi the cat.

**Try it online:** <https://tazriaohona.github.io/mochi-todo/>

![The nine screens of Mochi To-Do](preview.png)

## Features

- Add, complete and delete tasks, with a date and an alarm time
- Alarm that rings with the task name when the time comes
- Daily routine tasks that come back every day
- Points: **+5** for every completed task, **-3** for every failed task
  (a task that is still not done when its day is over)
- A celebration every time the points reach 50, 100, 150 ...
- Calendar, notes with search, and notifications
- Mochi the cat bounces, blinks, tilts its head, talks and cheers you on,
  and droops its ears when a task is missed
- Animations: a ringing alarm bell with a swinging clapper and sound waves,
  floating +5 / -3 points, numbers that count up, a shining points bar and
  confetti on the celebration screen

## Files

| File | What it is |
| --- | --- |
| `todo.c` | C backend: tasks, points, daily routine, alarm check, file storage |
| `index.html` | Web interface: 9 screens and Mochi |
| `preview.png` | Screenshot of all screens |
| `.github/workflows/pages.yml` | Tests `todo.c` and puts the app on GitHub Pages |

The C program saves everything in one text file, `todo_data.txt`, next to itself.
The first line is the points, then one task per line
(`done reminded daily failed date time name`):

```
47
0 0 1 0 2026-12-18 19:00 Read Book
```

## How to run (Windows + XAMPP)

You need GCC (for example MinGW), XAMPP and a web browser.

1. Open a terminal in this folder and compile the C program:
   ```
   gcc todo.c -o todo.exe
   ```
2. Copy `todo.exe` into `C:\xampp\cgi-bin\`
3. Create the folder `C:\xampp\htdocs\todo\` and copy `index.html` into it.
4. Start Apache in the XAMPP Control Panel.
5. Open <http://localhost/todo/> in the browser.
6. Press **Get Started**. Turn on **Alarm sound** in Settings (browsers only
   allow sound after you click something).
7. Open the Calendar, press **+**, choose the alarm time "(in 1 min)", save
   and wait. The page asks the C program every 5 seconds whether an alarm is
   due, so the alarm appears within about 5 seconds of the chosen minute.

If the page shows "Can't reach the C backend", Apache is not running, or
`todo.exe` is not in `C:\xampp\cgi-bin\`, or the page was opened as a file
instead of through `http://localhost/todo/`.

### Testing the C program without a browser

Make a text file `add.txt` with these five lines (use today's date or a later one):

```
add
Read Book
2026-12-18
19:00
0
```

and run, in Command Prompt inside `cgi-bin`:

```
todo.exe < add.txt
echo list | todo.exe
```

## How it runs on GitHub Pages

GitHub Pages can only host files; it cannot run a C program the way Apache
does. So on every push, GitHub Actions:

1. compiles `todo.c` with gcc and runs tests on it (add, complete, failed
   task, daily task, alarm, celebration, delete),
2. compiles the same `todo.c` to WebAssembly with Emscripten, so the browser
   can run it,
3. puts the page online.

The page then runs the C program once for every request, just like Apache
does, and keeps `todo_data.txt` in the browser's storage. Your tasks stay in
your own browser.

## The screens

| # | Screen | What it does |
| --- | --- | --- |
| 1 | Welcome | Get Started, or Login to tell Mochi your name |
| 2 | Home | greeting, today's overview, Calendar / Notes / Routine |
| 3 | Calendar | month view; days with tasks are bold with a dot |
| 4 | Add Task | date, task, alarm time, Daily Reminder |
| 5 | Notes | all tasks; search; tap a task to mark it done or delete it |
| 6 | Notifications | upcoming tasks, alarms that rang, missed and completed tasks |
| 7 | Alarm | rings with the task name; OK closes it |
| 8 | My Routine | daily tasks, today's points, total points bar |
| 9 | Celebration | every time the points reach a multiple of 50 |

## How the C program works

The web page sends a few lines of text to `/cgi-bin/todo.exe`, for example:

```
add
Read Book
2026-12-18
19:00
0
```

Apache starts `todo.exe` and gives it these lines as its input (stdin), so the
program reads them with `scanf`, just like reading from the keyboard.
Everything happens in `main()`, step by step:

1. gets the current date and time (`time`, `strftime`)
2. loads the points and tasks from `todo_data.txt` (while loop)
3. failed tasks: not done and the day is over → `failed = 1`, points - 3 (for loop, if)
4. daily tasks from an earlier day → moved to today (for loop, if)
5. reads the action and does it: add, complete, delete or list (if / else if)
6. alarm check for every task (for loop, if)
7. saves the points and tasks (for loop)
8. prints the answer for the web page (for loop)

The answer is plain text:

```
OK                                     (or: ERROR Task not found.)
47 0 1                                 points celebrate missed
0 1 1 0 0 2026-12-18 19:00 Read Book   one line per task:
                                       done reminded daily failed ring date time name
```

Main parts of `todo.c`:

| Part | What it does |
| --- | --- |
| `struct Task` | name, date, time, done, reminded, daily, failed |
| `tasks[100]` | array of up to 100 tasks; `count` = how many |
| `addTask()` | copies the new task into `tasks[count]`, `count++` |
| `deleteTask()` | shifts every later task one place left, `count--` |
| `completeTask()` | `done = 1`, points + 5; returns 1 at 50, 100, ... |
| `main()` | all the steps above |

Dates (`2026-12-18`) and times (`19:00`) are stored as text with the biggest
part first, so `strcmp()` can compare them directly:
`strcmp(date, today) < 0` means "the date is before today" and
`strcmp(now, time) >= 0` means "it is time".

## Questions and answers

**Why a structure?** One task has different kinds of data (text and numbers);
a struct keeps them together.

**Why an array?** To store many tasks; `tasks[i]` is task number i.

**Where is a for loop?** Failed tasks, daily tasks, alarm check, saving,
deleting (shifting), printing the list.

**Where is a while loop?** Loading the saved file, one task per line.

**Where is if-else?** Choosing the action (add / complete / delete) and
checking the input (wrong date, date in the past, full list, unknown task).

**Why functions?** Jobs we explain on their own (add, delete, complete) are
separate and easy to read. The rest stays in `main()` in numbered steps.

**How does delete work?** Every task after the deleted one moves one place
left, then `count` goes down by one.

**How does the alarm work?** It compares today's date and the current time
(`time` + `strftime`) with each task's date and time. `reminded = 1` makes sure each alarm rings only once.

**How do tasks stay after closing?** They are written to `todo_data.txt` and
read back at the start of every request.

**How does HTML talk to C?** Through CGI: JavaScript sends lines of text,
Apache runs `todo.exe` with those lines as its input, and sends back what the
program prints.

**Why JavaScript?** To send requests, update the screens, play the alarm sound
and animate Mochi.

**How are points given?** Completing a task adds 5 (not again if it is
already done). When the total is a multiple of 50, `completeTask()` returns 1
and the page shows the celebration.

**What is a failed task?** A task that is still not done when its day is over
(the date is before today). Step 3 of `main()` sets `failed = 1` and takes away
3 points, only once per task. Points never go below 0. A failed task cannot be
completed any more. A daily task that failed comes back the next day as a new,
pending task.

## Limits (on purpose, to keep the project simple)

- One user on one computer, at most 100 tasks, a text file instead of a database.
- The page must stay open for alarms; sound must be allowed once.
- A daily task is checked when the app is next used. If the app is not used
  for several days, a missed daily task costs 3 points only once.
