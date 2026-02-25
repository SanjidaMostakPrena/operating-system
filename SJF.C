//non premmtive
#include <stdio.h>

int main() {
    int n, i, j;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n], waiting[n], turnaround[n], completed[n];
    int temp, tempArrival;

    // Input arrival and burst times
    for(i = 0; i < n; i++) {
        printf("Enter arrival time for process %d: ", i + 1);
        scanf("%d", &arrival[i]);
        printf("Enter burst time for process %d: ", i + 1);
        scanf("%d", &burst[i]);
        completed[i] = 0; // not completed yet
    }

    int time = 0, completedCount = 0;
    int gantt[100]; // store execution order

    while(completedCount < n) {
        int minIndex = -1;
        int minBurst = 100000;

        // Find the process with smallest burst time that has arrived
        for(i = 0; i < n; i++) {
            if(arrival[i] <= time && !completed[i] && burst[i] < minBurst) {
                minBurst = burst[i];
                minIndex = i;
            }
        }

        if(minIndex == -1) {
            // CPU idle
            gantt[time] = -1;
            time++;
            continue;
        }

        // Process runs to completion
        for(j = 0; j < burst[minIndex]; j++) {
            gantt[time] = minIndex;
            time++;
        }

        completed[minIndex] = 1;
        completedCount++;

        turnaround[minIndex] = time - arrival[minIndex];
        waiting[minIndex] = turnaround[minIndex] - burst[minIndex];
    }

    // Display results
    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i + 1, arrival[i], burst[i], waiting[i], turnaround[i]);
    }

    // Calculate averages
    float totalWT = 0, totalTAT = 0;
    for(i = 0; i < n; i++) {
        totalWT += waiting[i];
        totalTAT += turnaround[i];
    }

    printf("\nAverage Waiting Time: %.2f", totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);

    // ----------------- Gantt Chart -----------------
    printf("\nGantt Chart:\n|");
    for(i = 0; i < time; i++) {
        if(gantt[i] == -1)
            printf(" Idle |");
        else
            printf(" P%d |", gantt[i] + 1);
    }

    printf("\n0");
    for(i = 1; i <= time; i++)
        printf("     %d", i);
    printf("\n");

    return 0;
}
