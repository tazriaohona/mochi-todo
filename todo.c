/*
 * Mochi To-Do List and Alarm Reminder System  (the C part)
 *
 * The web page sends a few lines of text and the program reads them with
 * scanf. For example, adding "Read Book" when one task is already saved:
 *     2026-12-18                          today's date
 *     18:30                               the time now
 *     5 1                                 saved points, number of tasks
 *     0 0 1 0 2026-12-18 08:00 Walk       the saved tasks, one per line
 *     add                                 the action
 *     Read Book                           the action's values
 *     2026-12-18
 *     19:00
 *     0
 * The program changes the task list and prints it back with printf.
 * The web page keeps what is printed and sends it again next time, so
 * the program itself does not need a file.
 *
 * Points: +5 for every completed task.
 *         -3 for every failed task (not done when its day is over).
 *         At 50, 100, 150 ... points the page shows a celebration.
 *
 * Compile:  gcc todo.c -o todo.exe
 */

#include <stdio.h>
#include <string.h>

/* One task. */
struct Task {
    char name[300];  /* task name, e.g. Read Book            */
    char date[11];   /* e.g. 2026-12-18                      */
    char time[6];    /* alarm time, e.g. 19:00               */
    int done;        /* 1 = completed                        */
    int reminded;    /* 1 = the alarm already rang           */
    int daily;       /* 1 = repeats every day                */
    int failed;      /* 1 = its day ended before it was done */
};

struct Task tasks[100];  /* all tasks (at most 100) */
int count = 0;           /* how many tasks we have  */
int points = 0;          /* reward points           */

/* Add a new task at the end of the array. */
void addTask(char newName[], char newDate[], char newTime[], int newDaily) {
    strcpy(tasks[count].name, newName);
    strcpy(tasks[count].date, newDate);
    strcpy(tasks[count].time, newTime);
    tasks[count].done = 0;
    tasks[count].reminded = 0;
    tasks[count].daily = newDaily;
    tasks[count].failed = 0;
    count++;
}

/* Delete a task: every task after it moves one place to the left. */
void deleteTask(int index) {
    int i;
    for (i = index; i < count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    count--;
}

/* Complete a task and give 5 points.
   Returns 1 when the points reach 50, 100, 150 ... (time to celebrate). */
int completeTask(int index) {
    tasks[index].done = 1;
    points = points + 5;
    if (points % 50 == 0) {
        return 1;
    }
    return 0;
}

int main() {
    char today[11] = "", now[6] = "";
    char action[20] = "";
    char taskName[300] = "", taskDate[20] = "", taskTime[20] = "";
    char message[100] = "";  /* stays empty when everything is fine */
    int ring[100];           /* ring[i] = 1 when task i's alarm rings now */
    int daily = 0, index = -1;
    int celebrate = 0;
    int missed = 0;          /* how many tasks failed just now */
    int i;

    /* 1. Today's date and the time now, sent by the web page,
          e.g. today = 2026-12-18, now = 19:00
          (The numbers in %10s and %5s stop the text from being longer
          than its array.) */
    scanf("%10s", today);
    scanf("%5s", now);

    /* 2. The saved points and tasks, sent back by the web page (for loop).
          First the points and how many tasks follow, then one task per line:
              done reminded daily failed date time name
          e.g.  0 0 1 0 2026-12-18 19:00 Read Book
          (%299[^\n] reads up to the end of the line, so a name can have
          spaces, and 299 stops it from being longer than the array.) */
    scanf("%d %d", &points, &count);
    if (count < 0) {
        count = 0;
    }
    if (count > 100) {
        count = 100;   /* the array has room for 100 tasks */
    }
    for (i = 0; i < count; i++) {
        scanf("%d %d %d %d %10s %5s %299[^\n]",
              &tasks[i].done, &tasks[i].reminded,
              &tasks[i].daily, &tasks[i].failed,
              tasks[i].date, tasks[i].time, tasks[i].name);
    }

    /* 3. Failed tasks: not done, and its day is already over.
          Dates are written biggest part first (year-month-day), so
          strcmp(date, today) < 0 means "the date is before today".
          Each failed task costs 3 points, only once. */
    for (i = 0; i < count; i++) {
        if (tasks[i].done == 0 && tasks[i].failed == 0 &&
            strcmp(tasks[i].date, today) < 0) {
            tasks[i].failed = 1;
            points = points - 3;
            missed++;
        }
    }
    if (points < 0) {
        points = 0;   /* points never go below 0 */
    }

    /* 4. Daily tasks from an earlier day come back today, pending again. */
    for (i = 0; i < count; i++) {
        if (tasks[i].daily == 1 && strcmp(tasks[i].date, today) < 0) {
            strcpy(tasks[i].date, today);
            tasks[i].done = 0;
            tasks[i].reminded = 0;
            tasks[i].failed = 0;
        }
    }

    /* 5. Read what the web page wants and do it. */
    scanf("%19s", action);

    if (strcmp(action, "add") == 0) {
        scanf(" %299[^\n]", taskName);   /* the whole line, spaces too */
        scanf("%19s", taskDate);
        scanf("%19s", taskTime);
        scanf("%d", &daily);

        if (strlen(taskDate) != 10 || strlen(taskTime) != 5) {
            strcpy(message, "Please choose a date and time.");
        } else if (strcmp(taskDate, today) < 0) {
            strcpy(message, "Please choose today or a later date.");
        } else if (count == 100) {
            strcpy(message, "The list is full (100 tasks).");
        } else {
            addTask(taskName, taskDate, taskTime, daily);
        }
    } else if (strcmp(action, "complete") == 0) {
        scanf("%d", &index);

        if (index < 0 || index >= count) {
            strcpy(message, "Task not found.");
        } else if (tasks[index].failed == 1) {
            strcpy(message, "Too late, this task was missed.");
        } else if (tasks[index].done == 0) {
            celebrate = completeTask(index);
        }
    } else if (strcmp(action, "delete") == 0) {
        scanf("%d", &index);

        if (index < 0 || index >= count) {
            strcpy(message, "Task not found.");
        } else {
            deleteTask(index);
        }
    }
    /* any other action ("list") only sends the list back */

    /* 6. Alarm: a task for today that is not done, not failed, has not
          rung yet, and its time has come. Times like 19:00 can also be
          compared with strcmp: strcmp(now, time) >= 0 means "it is time". */
    for (i = 0; i < count; i++) {
        ring[i] = 0;
        if (tasks[i].done == 0 && tasks[i].failed == 0 &&
            tasks[i].reminded == 0 && strcmp(tasks[i].date, today) == 0 &&
            strcmp(now, tasks[i].time) >= 0) {
            tasks[i].reminded = 1;
            ring[i] = 1;
        }
    }

    /* 7. Answer for the web page (plain text). The page shows it and
          keeps the points and tasks to send back next time.
              line 1:  OK   or   ERROR message
              line 2:  points celebrate missed
              then one line per task:
                  done reminded daily failed ring date time name */
    printf("Content-Type: text/plain\n");
    printf("Cache-Control: no-store\n\n");

    if (strcmp(message, "") == 0) {
        printf("OK\n");
    } else {
        printf("ERROR %s\n", message);
    }
    printf("%d %d %d\n", points, celebrate, missed);
    for (i = 0; i < count; i++) {
        printf("%d %d %d %d %d %s %s %s\n",
               tasks[i].done, tasks[i].reminded, tasks[i].daily,
               tasks[i].failed, ring[i], tasks[i].date, tasks[i].time,
               tasks[i].name);
    }
    return 0;
}
