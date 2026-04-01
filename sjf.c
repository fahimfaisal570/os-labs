#include <stdio.h>

struct Process {
    int id, at, bt, ct, tat, wt;
    int completed;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].id = i+1;
        printf("Enter AT and BT for P%d: ", p[i].id);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].completed = 0;
    }

    int completed = 0, current_time = 0;

    while(completed < n) {
        int idx = -1;
        int min_bt = 999999;

        for(int i = 0; i < n; i++) {
            if(p[i].at <= current_time && p[i].completed == 0) {
                if(p[i].bt < min_bt) {
                    min_bt = p[i].bt;
                    idx = i;
                }
            }
        }

        if(idx == -1) {
            current_time++;  // CPU idle
        } else {
            p[idx].ct = current_time + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            current_time = p[idx].ct;
            p[idx].completed = 1;
            completed++;
        }
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].id, p[i].at, p[i].bt,
            p[i].ct, p[i].tat, p[i].wt);
    }

    return 0;
}