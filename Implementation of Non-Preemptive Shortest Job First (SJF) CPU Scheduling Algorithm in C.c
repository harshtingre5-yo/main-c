#include <stdio.h>

int main()
{
    int n, i, j, time = 0;
    int at[20], bt[20], ct[20], tat[20], wt[20];
    int completed[20] = {0};
    int count = 0, shortest;
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nEnter Arrival Time and Burst Time:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d Arrival Time: ", i + 1);
        scanf("%d", &at[i]);

        printf("P%d Burst Time: ", i + 1);
        scanf("%d", &bt[i]);
    }

    while(count < n)
    {
        shortest = -1;

        // Find shortest available process
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && completed[i] == 0)
            {
                if(shortest == -1 || bt[i] < bt[shortest])
                {
                    shortest = i;
                }
            }
        }

        // If no process has arrived
        if(shortest == -1)
        {
            time++;
            continue;
        }

        // Execute selected process
        time = time + bt[shortest];

        ct[shortest] = time;
        tat[shortest] = ct[shortest] - at[shortest];
        wt[shortest] = tat[shortest] - bt[shortest];

        completed[shortest] = 1;
        count++;

        avg_tat += tat[shortest];
        avg_wt += wt[shortest];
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
