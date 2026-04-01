#include <stdio.h>

struct Process {
    int id, at, bt, ct, tat, wt;
};

void sortByArrival(struct Process p[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(p[i].at > p[j].at) {
                struct Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].id = i+1;
        printf("Enter AT and BT for P%d: ", p[i].id);
        scanf("%d %d", &p[i].at, &p[i].bt);
    }

    sortByArrival(p, n);

    int current_time = 0;

    for(int i = 0; i < n; i++) {

        if(current_time < p[i].at)
            current_time = p[i].at;

        p[i].ct = current_time + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        current_time = p[i].ct;
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].id, p[i].at, p[i].bt,
            p[i].ct, p[i].tat, p[i].wt);
    }

    return 0;
}