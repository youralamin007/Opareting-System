#include <stdio.h>

int main() {
    int n, r, i, j;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &r);

    int alloc[n][r], max[n][r], need[n][r];
    int total[r], avail[n+1][r], finish[n], safe[n];

    printf("\nEnter Allocation Matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<r;j++)
            scanf("%d",&alloc[i][j]);

    printf("\nEnter Max Matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<r;j++)
            scanf("%d",&max[i][j]);

    printf("\nEnter Total Resources:\n");
    for(i=0;i<r;i++)
        scanf("%d",&total[i]);

    for(i=0;i<r;i++){
        int sum=0;
        for(j=0;j<n;j++)
            sum+=alloc[j][i];
        avail[0][i]=total[i]-sum;
    }

    for(i=0;i<n;i++)
        for(j=0;j<r;j++)
            need[i][j]=max[i][j]-alloc[i][j];

    printf("\nNeed Matrix:\n");
    for(i=0;i<n;i++){
        for(j=0;j<r;j++)
            printf("%d ",need[i][j]);
        printf("\n");
    }

    for(i=0;i<n;i++)
        finish[i]=0;

    int count=0;

for(int k=0;k<n;k++){
    for(i=0;i<n;i++){
        if(!finish[i]){
            int j;
            for(j=0; j<r; j++){
                if(need[i][j] > avail[count][j])
                    break;
            }

            if(j == r){

                for(j=0;j<r;j++)
                    avail[count+1][j] = avail[count][j] + alloc[i][j];

                safe[count] = i;
                finish[i] = 1;
                count++;
            }
        }
    }
}

    if(count==n){
        printf("\nSystem is in SAFE state.\n");
        printf("Safe sequence: ");
        for(i=0;i<n;i++)
            printf("P%d ",safe[i]);

        // Print All Available Steps
        printf("\n\nAvailable Matrix (Step by Step):\n");
        for(i=0;i<=n;i++){
            printf("Step %d: ",i);
            for(j=0;j<r;j++)
                printf("%d ",avail[i][j]);
            printf("\n");
        }
    }
    else{
        printf("\nSystem is NOT in safe state (Deadlock possible).\n");
    }

    return 0;
}
