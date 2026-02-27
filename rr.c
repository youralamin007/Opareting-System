#include <stdio.h>
#define MAX 20

int main() {
    int n, tq;
    int at[MAX], bt[MAX], rt[MAX];
    int ct[MAX], tat[MAX], wt[MAX];
    int q[MAX], front = 0, rear = 0;
    int visited[MAX] = {0};
    int time = 0, completed = 0;
    float sumWT = 0, sumTAT = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);
        rt[i] = bt[i];
    }

    printf("\nEnter Time Quantum: ");
    scanf("%d", &tq);

    time = 0;
    for (int i = 0; i < n; i++) {
        if (at[i] <= time && visited[i] == 0) {
            q[rear++] = i;
            visited[i] = 1;
        }
    }

    while (completed < n) {
        if (front == rear) {
            time++;
            for (int i = 0; i < n; i++) {
                if (at[i] <= time && visited[i] == 0) {
                    q[rear++] = i;
                    visited[i] = 1;
                }
            }
            continue;
        }

        int idx = q[front++];

        if (rt[idx] > tq) {
            time   += tq;
            rt[idx] -= tq;
        } else {
            time    += rt[idx];
            rt[idx]  = 0;
            ct[idx]  = time;
            completed++;
        }

        for (int j = 0; j < n; j++) {
            if (at[j] <= time && visited[j] == 0) {
                q[rear++] = j;
                visited[j] = 1;
            }
        }

        if (rt[idx] > 0) {
            q[rear++] = idx;
        }
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i]  = tat[i] - bt[i];

        sumWT  += wt[i];
        sumTAT += tat[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Turnaround Time = %.2f", sumTAT / n);
    printf("\nAverage Waiting Time    = %.2f\n", sumWT / n);

    return 0;
}
