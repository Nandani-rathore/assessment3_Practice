#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int r , c , capacity;
int **arr;

struct queue{
    int vId;
    struct queue *next;
 
};

struct queue* front = NULL;
struct queue *rear = NULL;
int count = 0;

struct parked{
    int vId;
    int row;
    int col;
    struct parked *next;
};


struct parked *parkHead = NULL;

// check for duplicate
int vehicleExists(int vid){
    struct queue *q = front;
    while(q != NULL){
        if(q->vId == vid){
            return 1;
        }
        q = q->next;
    }

    struct parked *temp = parkHead;
    while(temp != NULL){
        if(temp->vId == vid){
            return 1;
        }
        temp = temp->next; 
    }
    return 0;
}

int isEmpty(){
    return front == NULL;
}

void enqueue(int vid){
    if(count >= capacity){
        printf("Queue is full.\n");
        return;
    }

    if(vehicleExists(vid)){
        printf("Vehicle id alreay exists.\n");
        return;
    }
    struct queue *newNode = malloc(sizeof(struct queue));

    if(newNode == NULL){
        printf("Memory allocation failed\n");
        return;
    }

    newNode->vId = vid;
    newNode->next = NULL;

    if(front == NULL){
        front = newNode;
        rear = newNode;
    }else{
        rear->next = newNode;
        rear = newNode;
    }
    count++;
    printf("%d Vehicle added to waiting queue\n" , vid);
}

int dequeue(){
    if(isEmpty()){
        printf("Queue is empty\n");
        return -1;
    }

    int val = front->vId;
    struct queue *temp = front;
    if(front == rear){
        front = NULL;
        rear = NULL;
    }

    else{
        front = front->next;
    }

    free(temp);
    count--;
    return val;
}

void park(){

    if(isEmpty()){
        printf("NO VEHICLES WAITING\n");
        return;
    }
    for(int i = 0 ; i < r ; i++){
        for(int j = 0 ; j < c ; j++){
            if(arr[i][j] == 0){
                int vid = dequeue();
                struct parked *newNode = malloc(sizeof(struct parked));

                if(newNode == NULL){
                    printf("Memory alloaction failed.\n");
                    return;
                }

                newNode->row = i;
                newNode->col = j;
                newNode->vId = vid;
                newNode->next = NULL;

                // insert at begining

                newNode->next = parkHead;
                parkHead = newNode;

                arr[i][j] = 1; 
                printf("vehicle %d parked at (%d %d)" , vid , i , j);
                return;
            }
        }
    }

    printf("Parking is full.\n");

}


void vehicleDeparture(int vid){
    struct parked *temp = parkHead;
    struct parked *prev = NULL;

    while(temp != NULL){
        if(temp->vId == vid){
            arr[temp->row][temp->col] = 0;

            if(prev == NULL){
                parkHead = parkHead->next;
            }else{
                prev->next = temp->next;
            }
            printf("vechicle is %d Exited from (%d , %d) :" , vid , temp->row , temp->col);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Vehicle not found.\n");
}

void display(){
    for(int i = 0; i < r ; i++){
        for(int j = 0 ; j < c ; j++){
            printf("%d " , arr[i][j]);
        }
        printf("\n");
    }
}

void displayWaitingQueue(){
    if(front == NULL){
        printf("Waiting queue is empty.\n");
        return;
    }

    printf("Waiting queue from (Front To Rear) :\n");
    struct queue *temp = front;
    while(temp != NULL){
        printf("%d " ,temp->vId );
        temp = temp->next;
    }
}

void blockSlot(int row , int col){
    if(row < 0 || col < 0 || row > r || col > c ){
        printf("Invalid position.\n");
        return;
    }

    if(arr[row][col] != 0){
        printf("Slot is not Vacent, so cannot blocked.\n");
        return;
    }

    arr[row][col] = -1;

    printf("Slot (%d , %d) blocked sucessfully.\n" ,row , col);
}

void freeMemory(){
    if(arr != NULL){
        for(int i = 0 ; i < r ; i++){
            free(arr[i]);
        }
    }
    free(arr);
    arr = NULL;

    // free queue
    while(front != NULL){
        struct queue *temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;
    count = 0;

    // free parkhead

    while(parkHead != NULL){
        struct parked *temp = parkHead;
        parkHead = parkHead->next;
        free(temp);
    }

}

int main(){
   
    printf("Enter row and columns:\n");
    scanf("%d%d" , &r , &c);

    if(r < 0 || c < 0){
        printf("Invalid dimensions.\n");
        return 0;
    }

    arr = (int **)malloc(r * sizeof(int *));
    if(arr == NULL){
        printf("Memory allocation is failed.\n");
        return 0;
    }

    int allocatedrow = 0;
    for(int i = 0 ; i < r ; i++){
        arr[i] = malloc(c * sizeof(int));

        if(arr[i] == NULL){
            printf("Memory allocation failed.\n");
            for(int j = 0 ; j < i ; j++){
                free(arr[j]);
            }
            free(arr);
            arr = NULL;

            return 0;
        }
        allocatedrow++;
    }

    // taking input

    printf("Enter parking values(0 , 1 , -1) :\n");
    for(int i = 0 ; i<r ; i++){
        for(int j = 0 ; j < c ; j++){
            scanf("%d" , &arr[i][j]);

            if(arr[i][j] != 0 && arr[i][j] != -1){
                printf("Invalid parking values.\n");
                freeMemory();
                return 0;
            }
        }
    }

    printf("Enter waiting queue capacity:\n");
    scanf("%d" , &capacity);

    if(capacity <= 0){
        printf("Invalid capacity\n");
        freeMemory();
        return 0;
    }



    // main commands
    int n;
    printf("Enter no of commands:\n");
    scanf("%d" ,&n);

    if(n < 0){
        printf("Invlaid no of commands\n");
        freeMemory();
        return 0;
    }

    char command[20];

    for(int i = 0 ; i < n ; i++){
        scanf("%19s" , command);

        if(strcmp(command , "ENQUEUE") == 0){
            int id;
            printf("Enter id:\n");
            scanf("%d" , &id);

            enqueue(id);
        }else if (strcmp(command, "PARK") == 0) {
            // because vid directly fatch from queue front
            park();
        }

        else if (strcmp(command, "EXIT") == 0) {

            int id;
            scanf("%d", &id);
            
            vehicleDeparture(id);
        }

        else if (strcmp(command, "DISPLAY") == 0) {

            display();
        }

        else if (strcmp(command, "WAITING") == 0) {
            displayWaitingQueue();
        }

        else if (strcmp(command, "BLOCK") == 0) {
            int row, col;
            scanf("%d %d", &row, &col);
            blockSlot(row, col);
        }

        else {
            printf("Invalid Command\n");
        }
    }
    freeMemory();
    return 0;
}
