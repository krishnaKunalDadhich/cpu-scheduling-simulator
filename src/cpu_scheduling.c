#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
    int start;
    int priority;
} Process;

void fcfs();
void sjf();
void priority_scheduling();
void round_robin();
void print_menu();

// Utility for sorting
int cmp_arrival(const void *a, const void *b) {
    Process *p = (Process *)a;
    Process *q = (Process *)b;
    if (p->arrival != q->arrival) return p->arrival - q->arrival;
    return p->pid - q->pid;
}

// ---------- MAIN ----------
int main() {
    int choice;
    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: fcfs(); break;
            case 2: sjf(); break;
            case 3: priority_scheduling(); break;
            case 4: round_robin(); break;
            case 0: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice. Try again.\n");
        }
        printf("\nPress Enter to return to menu...");
        getchar(); getchar();
    }
    return 0;
}

// ---------- MENU ----------
void print_menu() {
    printf("\n========== OS Algorithms Simulator ==========\n");
    printf("1. CPU Scheduling - FCFS\n");
    printf("2. CPU Scheduling - SJF (Non-Preemptive)\n");
    printf("3. CPU Scheduling - Priority Scheduling\n");
    printf("4. CPU Scheduling - Round Robin\n");
    printf("0. Exit\n");
    printf("============================================\n");
}

// ---------- FCFS ----------
void fcfs() {
    int n;
    printf("\nEnter number of processes: ");
    scanf("%d", &n);
    Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival and Burst time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
    }

    qsort(p, n, sizeof(Process), cmp_arrival);
    int time = 0;
    double total_wait = 0, total_turn = 0;

    printf("\nGantt Chart:\n");
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival) time = p[i].arrival;
        p[i].start = time;
        time += p[i].burst;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        total_wait += p[i].waiting;
        total_turn += p[i].turnaround;
        printf("| P%d ", p[i].pid);
    }
    printf("|\n");

    printf("\nPID\tArrival\tBurst\tStart\tComp\tWait\tTurn\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].start, p[i].completion, p[i].waiting, p[i].turnaround);

    printf("\nAverage Waiting Time = %.2f", total_wait / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_turn / n);
}

// ---------- SJF Non-Preemptive ----------
void sjf() {
    int n, completed = 0, time = 0;
    printf("\nEnter number of processes: ");
    scanf("%d", &n);
    Process p[n];
    int done[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival and Burst time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        done[i] = 0;
    }

    double total_wait = 0, total_turn = 0;
    printf("\nGantt Chart:\n");

    while (completed < n) {
        int idx = -1, min_burst = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].burst < min_burst) {
                min_burst = p[i].burst;
                idx = i;
            }
        }

        if (idx == -1) { time++; continue; }

        p[idx].start = time;
        time += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        done[idx] = 1;
        completed++;
        total_wait += p[idx].waiting;
        total_turn += p[idx].turnaround;

        printf("| P%d ", p[idx].pid);
    }
    printf("|\n");

    printf("\nPID\tArrival\tBurst\tStart\tComp\tWait\tTurn\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].start, p[i].completion, p[i].waiting, p[i].turnaround);

    printf("\nAverage Waiting Time = %.2f", total_wait / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_turn / n);
}

// ---------- PRIORITY Scheduling ----------
void priority_scheduling() {
    int n, completed = 0, time = 0;
    printf("\nEnter number of processes: ");
    scanf("%d", &n);
    Process p[n];
    int done[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival, Burst, and Priority for P%d: ", i + 1);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        done[i] = 0;
    }

    double total_wait = 0, total_turn = 0;
    printf("\nGantt Chart:\n");

    while (completed < n) {
        int idx = -1, min_pri = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].priority < min_pri) {
                min_pri = p[i].priority;
                idx = i;
            }
        }

        if (idx == -1) { time++; continue; }

        p[idx].start = time;
        time += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        done[idx] = 1;
        completed++;
        total_wait += p[idx].waiting;
        total_turn += p[idx].turnaround;

        printf("| P%d ", p[idx].pid);
    }
    printf("|\n");

    printf("\nPID\tArr\tBurst\tPri\tStart\tComp\tWait\tTurn\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].priority, p[i].start, p[i].completion, p[i].waiting, p[i].turnaround);

    printf("\nAverage Waiting Time = %.2f", total_wait / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_turn / n);
}

// ---------- ROUND ROBIN ----------
typedef struct Node {
    Process p;
    struct Node *next;
} Node;

void enqueue(Node **head, Node **tail, Process proc) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->p = proc; n->next = NULL;
    if (!*head) *head = *tail = n;
    else { (*tail)->next = n; *tail = n; }
}

Process dequeue(Node **head, Node **tail) {
    Process ret;
    if (!*head) { ret.pid = -1; return ret; }
    Node *t = *head;
    ret = t->p;
    *head = t->next;
    if (!*head) *tail = NULL;
    free(t);
    return ret;
}

void round_robin() {
    int n, quantum;
    printf("\nEnter number of processes: ");
    scanf("%d", &n);
    Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival and Burst time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].start = -1;
    }
    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    qsort(p, n, sizeof(Process), cmp_arrival);
    int time = 0, idx = 0, completed = 0;
    Node *head = NULL, *tail = NULL;
    double total_wait = 0, total_turn = 0;

    while (idx < n && p[idx].arrival <= time) enqueue(&head, &tail, p[idx++]);
    if (!head && idx < n) { time = p[idx].arrival; enqueue(&head, &tail, p[idx++]); }

    printf("\nGantt Chart:\n");
    while (completed < n) {
        if (!head) {
            if (idx < n) { time = p[idx].arrival; enqueue(&head, &tail, p[idx++]); }
            else break;
        }
        Process cur = dequeue(&head, &tail);
        if (cur.start == -1) cur.start = time;
        int exec = (cur.remaining > quantum) ? quantum : cur.remaining;
        printf("| P%d ", cur.pid);
        cur.remaining -= exec;
        time += exec;
        while (idx < n && p[idx].arrival <= time) enqueue(&head, &tail, p[idx++]);
        if (cur.remaining > 0) enqueue(&head, &tail, cur);
        else {
            cur.completion = time;
            cur.turnaround = cur.completion - cur.arrival;
            cur.waiting = cur.turnaround - cur.burst;
            total_wait += cur.waiting;
            total_turn += cur.turnaround;
            completed++;
        }
    }
    printf("|\n");
    printf("\nAverage Waiting Time = %.2f", total_wait / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_turn / n);
}