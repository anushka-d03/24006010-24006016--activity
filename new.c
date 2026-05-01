#include <stdio.h>
#include <string.h>

#define MAX_PATIENTS 100

typedef struct {
    int id;
    char name[50];
    int severity;      // 1=Critical, 2=Mid, 3=Normal
    char doctor[30];   // doctor assigned
} Patient;

Patient queue[MAX_PATIENTS];
int n = -1;  // number of patients in queue (index)

// Check if queue is empty
int isEmpty() {
    return n == -1;
}

// Check if queue is full
int isFull() {
    return n == MAX_PATIENTS - 1;
}

// Insert patient (enqueue) with automatic doctor allotment
void enqueue(int id, char name[], int severity) {
    if (isFull()) {
        printf("Queue is full! Cannot admit more patients.\n");
        return;
    }
    n++;
    queue[n].id = id;
    strcpy(queue[n].name, name);
    queue[n].severity = severity;

    // Allot doctor based on severity
    if (severity == 1) {
        strcpy(queue[n].doctor, "Dr. Sharma (Critical Care)");
    } else if (severity == 2) {
        strcpy(queue[n].doctor, "Dr. Patel (Mid‑Level)");
    } else {
        strcpy(queue[n].doctor, "Dr. Kulkarni (Normal)");
    }

    printf("Patient %s (ID: %d, Severity: %d) added to queue and assigned %s.\n",
           queue[n].name, queue[n].id, queue[n].severity, queue[n].doctor);
}

// Find index of patient with highest priority (lowest severity number)
int peek() {
    if (isEmpty()) return -1;

    int min_severity = queue[0].severity;
    int best_idx = 0;

    for (int i = 1; i <= n; i++) {
        if (queue[i].severity < min_severity) {
            min_severity = queue[i].severity;
            best_idx = i;
        }
    }
    return best_idx;
}

// Treat next highest‑priority patient (doctor starts treatment)
void dequeue() {
    int idx = peek();
    if (idx == -1) {
        printf("Patient queue is empty.\n");
        return;
    }

    Patient p = queue[idx];
    printf(">>> Treating patient: %s (ID: %d, Severity: %d) by %s\n",
           p.name, p.id, p.severity, p.doctor);

    // Shift remaining patients to fill the gap
    for (int i = idx; i < n; i++) {
        queue[i] = queue[i + 1];
    }
    n--;
}

// Display all patients in queue
void display() {
    if (isEmpty()) {
        printf("No patients in queue.\n");
        return;
    }
    printf("\n=== Current Patient Queue ===\n");
    printf("ID    Name                Severity  Assigned Doctor\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i <= n; i++) {
        printf("%-6d%-20s%-10d%-25s\n",
               queue[i].id,
               queue[i].name,
               queue[i].severity,
               queue[i].doctor);
    }
}

// Main: user enters patient details and chooses operations
int main() {
    int choice;
    int id, severity;
    char name[50];

    printf("=== Hospital Priority Queue (Doctor Allotment) ===\n");

    while (1) {
        printf("\n1. Register new patient (name + severity)\n");
        printf("2. Treat next patient\n");
        printf("3. Show current queue\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Patient ID: ");
                scanf("%d", &id);
                printf("Enter Patient Name: ");
                scanf(" %[^\n]", name);  // read name with spaces
                printf("Enter Severity (1=Critical, 2=Mid, 3=Normal): ");
                scanf("%d", &severity);

                if (severity < 1 || severity > 3) {
                    printf("Invalid severity. Use 1, 2, or 3.\n");
                } else {
                    enqueue(id, name, severity);
                }
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting hospital system.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}