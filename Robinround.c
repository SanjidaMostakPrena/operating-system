//robin round
#include <stdio.h>

int main()
{
    int n, tq;
    int bt[20], rt[20], at[20];
    int wt[20], tat[20], ct[20];
    int i, time = 0, remain;
    int flag;

    // Step 1: Input number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Step 2: Input Arrival Time and Burst Time
    for(i = 0; i < n; i++)
    {
        printf("Enter arrival time for P%d: ", i+1);
        scanf("%d", &at[i]);
        printf("Enter burst time for P%d: ", i+1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i]; // Remaining time initially = Burst time
    }

    // Step 3: Input Time Quantum
    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    remain = n; // All processes are initially remaining
    time = 0;

    printf("\nGantt Chart:\n");

    while(remain != 0)
    {
        flag = 0;
        for(i = 0; i < n; i++)
        {
            if(rt[i] > 0 && at[i] <= time)
            {
                flag = 1;
                if(rt[i] <= tq)
                {
                    time += rt[i];
                    printf("| P%d (%d) ", i+1, time);
                    ct[i] = time;               // Exit/Completion Time
                    wt[i] = ct[i] - bt[i] - at[i]; // Waiting Time
                    rt[i] = 0;
                    remain--;
                }
                else
                {
                    rt[i] -= tq;
                    time += tq;
                    printf("| P%d (%d) ", i+1, time);
                }
            }
        }

        // If no process has arrived, increment time
        if(flag == 0)
            time++;
    }

    // Step 4: Calculate Turnaround Time
    for(i = 0; i < n; i++)
    {
        tat[i] = bt[i] + wt[i]; // Turnaround Time = Burst + Waiting
    }

    // Step 5: Print results
    printf("\n\nProcess\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n", i+1, at[i], bt[i], ct[i], wt[i], tat[i]);
    }

    return 0;
}