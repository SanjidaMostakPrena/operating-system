//preemtive
#include <stdio.h>

int main() {
    int n, i, t = 0, minIndex;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n], remaining[n];
    int waiting[n], turnaround[n], response[n];
    int firstStart[n];
    int completed = 0;

    // Input
    for(i = 0; i < n; i++) {
        printf("Enter arrival time for process %d: ", i + 1);
        scanf("%d", &arrival[i]);

        printf("Enter burst time for process %d: ", i + 1);
        scanf("%d", &burst[i]);

        remaining[i] = burst[i];
        firstStart[i] = -1;
    }

    int gantt[100];   // store execution order (max 100 time units)

    while(completed < n) {
        minIndex = -1;
        int minTime = 100000;

        // Find shortest remaining time process
        for(i = 0; i < n; i++) {
            if(arrival[i] <= t && remaining[i] > 0 && remaining[i] < minTime) {
                minTime = remaining[i];
                minIndex = i;
            }
        }

        if(minIndex == -1) {
            gantt[t] = -1;  // CPU idle
            t++;
            continue;
        }

        if(firstStart[minIndex] == -1)
            firstStart[minIndex] = t;

        gantt[t] = minIndex;   // store process index
        remaining[minIndex]--;
        t++;

        if(remaining[minIndex] == 0) {
            completed++;
            turnaround[minIndex] = t - arrival[minIndex];
            waiting[minIndex] = turnaround[minIndex] - burst[minIndex];
            response[minIndex] = firstStart[minIndex] - arrival[minIndex];
        }
    }

    // Print Gantt Chart
    printf("\n\nGantt Chart:\n|");
    for(i = 0; i < t; i++) {
        if(gantt[i] == -1)
            printf(" Idle |");
        else
            printf(" P%d |", gantt[i] + 1);
    }

    printf("\n0");
    for(i = 1; i <= t; i++)
        printf("     %d", i);

    // Print table
    printf("\n\nProcess\tAT\tBT\tWT\tTAT\tRT\n");
    float avgWT = 0, avgTAT = 0, avgRT = 0;

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, arrival[i], burst[i],
               waiting[i], turnaround[i], response[i]);

        avgWT += waiting[i];
        avgTAT += turnaround[i];
        avgRT += response[i];
    }

    printf("\nAverage Waiting Time: %.2f", avgWT/n);
    printf("\nAverage Turnaround Time: %.2f", avgTAT/n);
    printf("\nAverage Response Time: %.2f\n", avgRT/n);

    return 0;
}
