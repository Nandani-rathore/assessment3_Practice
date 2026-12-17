#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAXM 100

int M;
int Q;
int count = 0;

//linklist
struct Node{
    int pId;
    char name[50];
    int priority;
    int burstTime;
    char status[20];
    struct Node* next;
};

struct queue{
    int pId;
    struct queue *next;

};

struct stack{
    int pid;
    struct stack *next;
};

struct HashMap{
    int pid;
    struct Node* process;
    struct HashMap *next;
};

struct HashMap *hashTable[MAXM];

struct queue* front = NULL;
struct queue *rear = NULL;

struct stack *top = NULL;

struct Node* head = NULL;
struct Node* tail = NULL;

void initilize(){
    for(int i = 0 ; i < M ; i++){
        hashTable[i] = NULL;
    }
}

int hashFunction(int key){
    return key % M;
}

int insertHashMap(struct Node* process){
    int index = hashFunction(process->pId);

    struct HashMap *newNode = malloc(sizeof(struct HashMap));

    if(newNode == NULL){
        printf("Memory allocation is failed.\n");
        return 0;
    }

    newNode->pid = process->pId;
    newNode->process = process;

    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    return 1;

}

void deleteHashMap(int pid){
    int index = hashFunction(pid);

    struct HashMap *temp = hashTable[index];
    struct HashMap *prev = NULL;

    while(temp != NULL){
        if(temp->pid == pid){
            if(prev == NULL){
                hashTable[index] = hashTable[index]->next;
            }else{
                prev ->next = temp->next;
            }

            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

}



int enqueue(int pid){

    if(count >= Q){
        return 0;
    }
    struct queue *newNode = malloc(sizeof(struct queue));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return 0;
    }

    newNode->pId = pid;
    newNode->next = NULL;

    if(front == NULL){
        front = newNode;
        rear = newNode;
    }else{
        rear->next = newNode;
        rear = newNode;
    }
    count++;
    return 1;
}

int dequeue(){
    if(front == NULL){
        printf("Queue is empty.\n");
        return -1;
    }

    struct queue *temp = front;
    int id = temp->pId;
    front = front->next;

    if(front == NULL){
        rear = NULL;
    }
    free(temp);
    count--;
    return id;
 
}

// stack push
int push(int pid){
    struct stack *newNode = malloc(sizeof(struct stack));

    if(newNode == NULL){
        printf("Memory allocation is failed.\n");
        return 0;
    }

    newNode->pid = pid;
    newNode->next = top;

    top = newNode;
    return 1;

}

int pop(){
    if(top == NULL){
        return -1;
    }

    struct stack *temp = top;
    int val = top->pid;

    top = top->next;
    free(temp);
    return val;
}

struct Node* searchProcess(int pid){
    int index = hashFunction(pid);

    struct HashMap* temp = hashTable[index];

    while(temp != NULL){
        if(temp->pid == pid){
            return temp->process;
        }
        temp = temp->next;
    }

    return NULL;
}

void create(int pid , char name[] , int priority  , int burstTime){
    // check pid exist in hash map
    if(searchProcess(pid) != NULL){
        printf("Process already exists.\n");
        return ;
    }

    // if not exist in hashmap

    if(count >= Q){
        printf("Ready queue is full\n");
        return;
    }

    struct Node* newNode = malloc(sizeof(struct Node));
    if(newNode == NULL){
        printf("Memory allocation is failed.\n");
        return;
    }

    // insert to ll
    newNode->pId = pid;
    strcpy(newNode->name , name);
    newNode->priority = priority;
    newNode->burstTime = burstTime;
    strcpy(newNode->status , "READY");
    newNode->next = NULL;
    
    if(insertHashMap(newNode) == 0){
        free(newNode);
        printf("Memory allocation is failed.\n");
        return;
    }

     // insert into queue
    if(enqueue(pid) == 0){
        deleteHashMap(pid);
        free(newNode);
        printf("Memory allocation is failed.\n");
        return;
    }

    // insert into ll
    if(head == NULL){
        head = newNode;
        tail = newNode;
    }else{
        tail->next = newNode;
        tail = newNode;
    }

    printf("Precess %d created sucessfully.\n" ,pid);
}

void execute(){
    
    if(front == NULL){
        printf("No processes are ready.\n");
        return;
    }

    int pid = front->pId;
    struct Node *process = searchProcess(pid);

    struct stack *newNode = malloc(sizeof(struct stack));
    if(newNode == NULL){
        printf("memory allocation is failed.\n");
        return;
    }

    int id = dequeue();

    strcpy(process->status , "Running");
    printf("\nExecuting %d %s\n" , process->pId , process->name);

    strcpy(process->status , "COMPLETED");  

    newNode->pid = pid;
    newNode->next = top;
    top = newNode;

    printf("Process %d Executed sucessfully.\n" , pid);

}


void rollback(){
    if(top == NULL){
        printf("No process is completed to rollback.\n");
        return;
    }
    if(count >= Q){
        printf("Ready queue is full\n");
        return;
    }

    // allocate it to queue node
    int pid = top->pid;
    struct Node* process = searchProcess(pid);

    if(process == NULL){
        return;
    }

    if(enqueue(pid) == 0){
        return;
    }

    pop();
    strcpy(process->status, "READY");

    printf("\nRollback sucessfull : %d\n" , pid);
}

void search(int pid){
    struct Node* temp = searchProcess(pid);

    if(temp == NULL){
        printf("Process not found.\n");
        return;
    }

    printf("\n process Found:\n");
    printf("%d %s %d %d %s \n" , temp->pId , temp->name , temp->priority , 
    temp->burstTime , temp->status);

}


void display(){

    if(head == NULL){
        printf("No process registered.\n");
        return;
    }

    struct Node* temp = head;

    while(temp != NULL){
        printf("%d %s %d %d %s\n",temp->pId ,temp->name , temp->priority , temp->burstTime , temp->status);
        temp = temp->next;
    }
}

void displayReadyQueue(){
    if(front == NULL){
        printf("Queue is empty.\n");
        return;
    }

    printf("\nReady queue is:\n");
    struct queue *temp = front;

    while(temp != NULL){
        printf("%d " , temp->pId);
        temp = temp->next;
    }
    printf("\n");
}

void freeMemory(){
    // free linklist

    struct Node* temp = head;

    while(temp != NULL){
        struct Node* next = temp->next;
        free(temp);
        temp = next;
    }
    head = NULL;
    tail = NULL;


    // free Queue 

    while(front != NULL){
        struct queue *temp = front;
        front = front->next ;
        free(temp);
    }
    rear = NULL;
    count = 0;

    // free stack

    while(top != NULL){
        struct stack* temp = top;
        top = top->next;
        free(temp);
    }

    // free hashMap

    for(int i = 0 ; i< M ; i++){
        struct HashMap *temp = hashTable[i];

        while(temp != NULL){
            struct HashMap *next = temp->next;
            free(temp);
            temp = next;
        }
        hashTable[i] = NULL;
    }
}



int main() {
    int pid, priority, burstTime;
    int N;
    char name[50];
    char command[20];

    printf("Enter M and N value:");
    scanf("%d %d", &M, &Q);

    if(M < 1 || M > 100 || Q < 1 || Q > 100) {
        printf("Invalid M or Q\n");
        return 0;
    }

    //initialize Hash Map
    initilize();

    // no of commands
    scanf("%d", &N);

    if(N < 1 || N > 200) {
        printf("invalid number of commands\n");
        freeMemory();
        return 0;
    }

    // Process commands
    for(int i = 0; i < N; i++) {
        scanf("%19s", command);
        if(strcmp(command, "CREATE") == 0) {

            scanf("%d %49s %d %d",
                  &pid, name, &priority, &burstTime);

            if(pid < 1 || pid > 99999 ||
               priority < 1 || priority > 10 ||
               burstTime < 1 || burstTime > 1000) {
                printf("Invalid process details\n");
                continue;
            }
            create(pid, name, priority, burstTime);
        }
        else if(strcmp(command, "EXECUTE") == 0) {
            execute();
        }
        else if(strcmp(command, "ROLLBACK") == 0) {
            rollback();
        }
        else if(strcmp(command, "SEARCH") == 0) {
            scanf("%d", &pid);
            if(pid < 1 || pid > 99999) {
                printf("Invalid PID\n");
                continue;
            }
            search(pid);
        }
        else if(strcmp(command, "DISPLAY") == 0) {

            display();
        }
        else if(strcmp(command, "READY") == 0) {
            displayReadyQueue();
        }

        else if(strcmp(command, "EXIT") == 0) {
            break;
        }

        else {
            printf("Invalid command\n");
        }
    }

    freeMemory();

    return 0;
}
