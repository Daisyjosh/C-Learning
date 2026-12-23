#include <stdio.h>
#include <stdlib.h>

int main(){
    int pages,frames;
    int pageFaults, pageHits;
    int front = 0;
    scanf("%d",&pages);
    int referenceStrings[pages];
    for(int i=0; i<pages; i++){
        printf("%d",&referenceStrings[i]);
    }
    scanf("%d",&frames);
    for(int j=0; j<frames; j++){
        memory[j] = -1;
    }

    for(int i=0; i<pages; i++){
        int page = referenceStrings[i];
        int found = 0;

        for(int j=0; j<frames; j++){
            if(memory[j] == page){
                found = 1;
                break;
            }
        }

        if(found){
            pageHits++;

        }
        else{
            pageFaults++;
            memory[front] = page;
            front = (front + 1) % frames;
        }

        for(int j=0; j<frames; j++){
            if(memory[j] == -1){
                printf(" ");
            }
            else{
                printf("%d ",memory[j]);
            }
        }

        printf("\n");
    }

    printf("Total Page Faults: %d\n",pageFaults);
    printf("Total Page Hits: %d\n",pageHits);
}