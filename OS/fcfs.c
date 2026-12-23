#include <stdio.h>

int main() {
    int n;
    int arrival[100], burst[100];
    int completion[100], turnaround[100], waiting[100];
    int currentTime = 0;
    float totalWaiting = 0, totalTurnaround = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &arrival[i], &burst[i]);
    }

    for (int i = 0; i < n; i++) {
        if (currentTime < arrival[i]) {
            currentTime = arrival[i];
        }

        currentTime += burst[i];
        completion[i] = currentTime;
        turnaround[i] = completion[i] - arrival[i];
        waiting[i] = turnaround[i] - burst[i];

        totalWaiting += waiting[i];
        totalTurnaround += turnaround[i];
    }

    printf("Process AT BT CT TAT WT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d %d %d %d %d %d\n",
            i + 1, arrival[i], burst[i],
            completion[i], turnaround[i], waiting[i]);
    }

    printf("Average Waiting Time: %.2f\n", totalWaiting / n);
    printf("Average Turnaround Time: %.2f\n", totalTurnaround / n);

    return 0;
}