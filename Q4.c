#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastAccess;
};

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);

    struct Book shelf[1000];
    int count = 0;
    int time = 0;

    while (Q--) {
        char op[10];
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {

            int x, y;
            scanf("%d %d", &x, &y);

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if (found != -1) {
                shelf[found].popularity = y;
                shelf[found].lastAccess = ++time;
            } 
            else {
                if (count == capacity) {
                    int minIndex = 0;
                    for (int i = 1; i < count; i++) {
                        if (shelf[i].lastAccess < shelf[minIndex].lastAccess) {
                            minIndex = i;
                        }
                    }

                    for (int i = minIndex; i < count - 1; i++) {
                        shelf[i] = shelf[i + 1];
                    }
                    count--;
                }

                shelf[count].id = x;
                shelf[count].popularity = y;
                shelf[count].lastAccess = ++time;
                count++;
            }
        } 
        else {  
            int x;
            scanf("%d", &x);

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if (found != -1) {
                printf("%d\n", shelf[found].popularity);
                shelf[found].lastAccess = ++time;
            } else {
                printf("-1\n");
            }
        }
    }

    return 0;
}
