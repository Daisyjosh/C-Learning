
#include <stdio.h>

int main(){
    int pages[] = {1,3,0,3,5,6,3};
    int n = sizeof(pages) / sizeof(pages[0]);
    int frames[3] = {-1,-1,-1};
    int capacity = 3;
    int pointer = 0;
    int pageFaults = 0;

    for(int i = 0; i < n; i++){
        int found = 0;

        for(int j = 0; j < capacity; j++){
            if(frames[j] == pages[i]){
                found = 1;
                break;
            }
        }

        if(!found){
            frames[pointer] = pages[i];
            pointer = (pointer + 1) % capacity;
            pageFaults++;
        }

        printf("%d\t", pages[i]);

        for(int j = 0; j < capacity; j++){
            if(frames[j] == -1){
                printf("-\t");
            }
            else{
                printf("%d\t", frames[j]);
            }
        }

        printf("%s\n", found ? "Hit" : "Fault");
    }

    printf("\nTotal Page Faults: %d\n", pageFaults);
    printf("Total Page Hits: %d\n", n - pageFaults);

    return 0;
}
