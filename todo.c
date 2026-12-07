/*
 * Mochi To-Do List and Alarm Reminder System  (the C part)
 *
 * The web page sends a few lines of text, for example:
 *     add
 *     Read Book
 *     2026-12-18T19:00
 *     0
 * Apache runs this program (CGI). The program reads those lines, changes
 * the task list, saves it to text files and prints the list back.
 *
 * Points: +5 for every completed task.
 *         -3 for every failed task (not done when its day is over).
 *
 * Compile:  gcc todo.c -o todo.exe
 */

#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100     /* most tasks we can store          */
#define GOAL 50     /* celebration at 50, 100, 150 ...  */
#define BONUS 5     /* points for a completed task      */
#define PENALTY 3   /* points lost for a failed task    */

/* One task. */
struct Task {
    char name[256];  /* task name                                 */
    char due[20];    /* date and alarm time, e.g. 2026-12-18T19:00 */
    int done;        /* 1 = completed                             */
    int reminded;    /* 1 = the alarm already rang                */
    int daily;       /* 1 = repeats every day (daily routine)     */
    int failed;      /* 1 = its day ended before it was done      */
};

struct Task tasks[MAX];  /* all tasks                 */
int count = 0;           /* how many tasks are stored */
int points = 0;          /* reward points             */

/* Read one line sent by the web page and remove the Enter at its end. */
void readLine(char text[], int size) {
    text[0] = '\0';
    fgets(text, size, stdin);
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '\n' || text[i] == '\r') {
            text[i] = '\0';
        }
    }
}

/* Add a new task at the end of the array. */
void addTask(char name[], char due[], int daily) {
    strcpy(tasks[count].name, name);
    strcpy(tasks[count].due, due);
    tasks[count].done = 0;
    tasks[count].reminded = 0;
    tasks[count].daily = daily;
    tasks[count].failed = 0;
    count++;
}

/* Delete a task: every task after it moves one place to the left. */
void deleteTask(int index) {
    for (int i = index; i < count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    count--;
}

/* Complete a task and give 5 points.
   Returns 1 when the points reach 50, 100, 150 ... (celebration). */
int completeTask(int index) {
    tasks[index].done = 1;
    points = points + BONUS;
    if (points % GOAL == 0) {
        return 1;
    }
    return 0;
}

int main() {
    char action[20], name[256], due[20], number[20];
    char now[20], today[11];
    char message[100] = "";   /* stays empty when everything is fine */
    int alarm[MAX];           /* alarm[i] = 1 when task i rings now   */
    int celebrate = 0;
    int missed = 0;           /* how many tasks failed just now       */
    int index;
    FILE *fp;

    /* 1. Current date and time, e.g. now = "2026-12-18T19:00",
          today = "2026-12-18". */
    time_t t = time(NULL);
    strftime(now, sizeof(now), "%Y-%m-%dT%H:%M", localtime(&t));
    strncpy(today, now, 10);
    today[10] = '\0';

    /* 2. Load the saved points and tasks (while loop).
          One task per line:  done reminded daily failed due name
          Example:            0 0 1 0 2026-12-18T19:00 Read Book   */
    fp = fopen("todo_points.txt", "r");
    if (fp != NULL) {
        fscanf(fp, "%d", &points);
        fclose(fp);
    }

    fp = fopen("todo_tasks.txt", "r");
    if (fp != NULL) {
        /* %255[^\n] reads the rest of the line, so names can have spaces */
        while (count < MAX && fscanf(fp, "%d %d %d %d %19s %255[^\n]",
                                     &tasks[count].done, &tasks[count].reminded,
                                     &tasks[count].daily, &tasks[count].failed,
                                     tasks[count].due, tasks[count].name) == 6) {
            count++;
        }
        fclose(fp);
    }

    /* 3. Failed tasks: not done, and its day is already over.
          Each one costs 3 points, only once. Points never go below 0. */
    for (int i = 0; i < count; i++) {
        if (tasks[i].done == 0 && tasks[i].failed == 0 &&
            strncmp(tasks[i].due, today, 10) < 0) {
            tasks[i].failed = 1;
            points = points - PENALTY;
            missed++;
        }
    }
    if (points < 0) {
        points = 0;
    }

    /* 4. Daily routine: a daily task from an earlier day comes back today
          (same time) and is pending again. */
    for (int i = 0; i < count; i++) {
        if (tasks[i].daily == 1 && strncmp(tasks[i].due, today, 10) < 0) {
            strncpy(tasks[i].due, today, 10);   /* change only the date */
            tasks[i].done = 0;
            tasks[i].reminded = 0;
            tasks[i].failed = 0;
        }
    }

    /* 5. Do what the web page asked: add, complete, delete or list. */
    readLine(action, sizeof(action));

    if (strcmp(action, "add") == 0) {
        readLine(name, sizeof(name));
        readLine(due, sizeof(due));
        readLine(number, sizeof(number));   /* "1" = daily task */

        if (name[0] == '\0' || name[0] == ' ') {
            strcpy(message, "Please enter a task name.");
        } else if (strlen(due) != 16 || due[10] != 'T') {
            strcpy(message, "Please choose a date and time.");
        } else if (strncmp(due, today, 10) < 0) {
            strcpy(message, "Please choose today or a later date.");
        } else if (count == MAX) {
            strcpy(message, "The list is full (100 tasks).");
        } else {
            addTask(name, due, strcmp(number, "1") == 0);
        }
    } else if (strcmp(action, "complete") == 0 || strcmp(action, "delete") == 0) {
        readLine(number, sizeof(number));   /* task number */

        if (sscanf(number, "%d", &index) != 1 || index < 0 || index >= count) {
            strcpy(message, "Task not found.");
        } else if (strcmp(action, "delete") == 0) {
            deleteTask(index);
        } else if (tasks[index].failed == 1) {
            strcpy(message, "Too late, this task was missed.");
        } else if (tasks[index].done == 0) {
            celebrate = completeTask(index);
        }
    }
    /* any other action ("list") only shows the list */

    /* 6. Alarm: not done, not failed, not rung yet, and the time has come.
          Times are text with the biggest unit first, so strcmp can
          compare them: strcmp(now, due) >= 0 means "the time has come". */
    for (int i = 0; i < count; i++) {
        alarm[i] = 0;
        if (tasks[i].done == 0 && tasks[i].failed == 0 &&
            tasks[i].reminded == 0 && strcmp(now, tasks[i].due) >= 0) {
            tasks[i].reminded = 1;
            alarm[i] = 1;
        }
    }

    /* 7. Save the points and tasks (for loop). */
    fp = fopen("todo_points.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%d\n", points);
        fclose(fp);
    }

    fp = fopen("todo_tasks.txt", "w");
    if (fp != NULL) {
        for (int i = 0; i < count; i++) {
            fprintf(fp, "%d %d %d %d %s %s\n", tasks[i].done, tasks[i].reminded,
                    tasks[i].daily, tasks[i].failed, tasks[i].due, tasks[i].name);
        }
        fclose(fp);
    }

    /* 8. Answer for the web page (plain text):
          line 1:  OK   or   ERROR message
          line 2:  points goal penalty celebrate missed
          then one line per task:  done reminded daily failed alarm due name */
    printf("Content-Type: text/plain\n");
    printf("Cache-Control: no-store\n\n");

    if (message[0] == '\0') {
        printf("OK\n");
    } else {
        printf("ERROR %s\n", message);
    }
    printf("%d %d %d %d %d\n", points, GOAL, PENALTY, celebrate, missed);
    for (int i = 0; i < count; i++) {
        printf("%d %d %d %d %d %s %s\n", tasks[i].done, tasks[i].reminded,
               tasks[i].daily, tasks[i].failed, alarm[i], tasks[i].due, tasks[i].name);
    }
    return 0;
}
