#include <stdio.h>

int main()
{
    int n, i, quantum;
    int at[20], bt[20], rt[20];
    int ct[20], tat[20], wt[20];
    int time = 0, completed = 0;
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    printf("\nEnter Arrival Time and Burst Time:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d Arrival Time: ", i + 1);
        scanf("%d", &at[i]);

        printf("P%d Burst Time: ", i + 1);
        scanf("%d", &bt[i]);

        rt[i] = bt[i];
    }

    while(completed < n)
    {
        int executed = 0;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0)
            {
                executed = 1;

                if(rt[i] > quantum)
                {
                    time = time + quantum;
                    rt[i] = rt[i] - quantum;
                }
                else
                {
                    time = time + rt[i];
                    rt[i] = 0;

                    ct[i] = time;
                    completed++;
                }
            }
        }

        // If no process is available
        if(executed == 0)
        {
            time++;
        }
    }

    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avg_tat += tat[i];
        avg_wt += wt[i];
    }

    printf("\n---------------------------------------------");
    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT");
    printf("\n---------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("---------------------------------------------\n");

    printf("Average Turnaround Time = %.2f\n", avg_tat / n);
    printf("Average Waiting Time    = %.2f\n", avg_wt / n);

    return 0;
}
