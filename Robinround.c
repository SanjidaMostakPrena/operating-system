#include <stdio.h>

int main() {
    int n, tq;
    int at[20], bt[20], rt[20];
    int ct[20], tat[20], wt[20];
    int i, time = 0, remain, flag;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter arrival time for P%d: ", i+1);
        scanf("%d", &at[i]);

        printf("Enter burst time for P%d: ", i+1);
        scanf("%d", &bt[i]);

        rt[i] = bt[i];   // remaining time
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    remain = n;

    printf("\nGantt Chart:\n");

    while(remain != 0) {
        flag = 0;

        for(i = 0; i < n; i++) {
            if(rt[i] > 0 && at[i] <= time) {
                flag = 1;

                if(rt[i] <= tq) {
                    time += rt[i];
                    printf("| P%d (%d) ", i+1, time);

                    ct[i] = time;
                    rt[i] = 0;
                    remain--;
                }
                else {
                    rt[i] -= tq;
                    time += tq;
                    printf("| P%d (%d) ", i+1, time);
                }
            }
        }

        if(flag == 0)
            time++;   // if no process arrived
    }

    float total_wt = 0, total_tat = 0;

    printf("\n\nFinal Table\n");
    printf("Process\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        total_wt += wt[i];
        total_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
