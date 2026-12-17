#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Masterll{
    int taskId;
    char taskName[50];
    char status[20];
    struct Masterll *next;
};

struct waitingQueue{
  struct Masterll *process;
  struct waitingQueue *next;  
};

struct stack{
    struct Masterll *process;
    struct stack *next;
};

struct waitingQueue *front = NULL;
struct waitingQueue *rear = NULL;

struct Masterll *head = NULL;
struct Masterll *tail = NULL;

struct stack *top = NULL;

int count = 0;
int Q = 100;
// where Q is the capacity

int enqueue(struct Masterll *process){
    if(count >= Q){
        printf("Ready Queue is FULL\n");
        return 0;
    }

    struct waitingQueue *q = malloc(sizeof(struct waitingQueue));

    if(q == NULL){
        printf("Memory allocation failed.\n");
        return 0;
    }

    q->process = process;
    q->next = NULL;

    if(front == NULL){
        front = q;
        rear = q;
    }else{
        rear->next = q;
        rear = q;
    }
    count++;
    return 1;
    
}

struct Masterll* dequeue(){
    if(front == NULL){
        //prinf("Waiting queue is empty.\n");
        return NULL;
    }

    struct waitingQueue *temp = front;
    struct Masterll *process = front->process;

    front = front->next;

    if(front == NULL){
        rear = NULL;
    }
    free(temp);
    count--;
    return process;
}

int push(struct Masterll *Node){
    struct stack *newNode = malloc(sizeof(struct stack));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return 0;
    }

    newNode->process = Node;
    newNode->next = top;
    top = newNode;
    return 1;
}

struct Masterll* pop(){
    if(top == NULL){
        printf("Stack is empty.\n");
        return NULL;
    }

    struct stack *temp = top;
    struct Masterll *process = temp->process;
    top = top->next;
    free(temp);
    return process;

}

struct Masterll *search(int id){
    struct Masterll *temp = head;

    while(temp != NULL){
        if(temp->taskId == id){
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}


void ADD(int id , char name[]){

     // check for duplicate task
     if(search(id) != NULL){
        printf("DUPLICATE TASK.\n");
        return;
     }

    struct Masterll *newNode = malloc(sizeof(struct Masterll));

    if(newNode == NULL){
        printf("Memory allocation is failed.\n");
        return;
    }

    newNode->taskId = id;
    strcpy(newNode->taskName , name);
    strcpy(newNode->status,"WAITING");
    newNode->next = NULL;

   

    // add to waiting queue 
    if(enqueue(newNode) == 0){
        // printf("Memory allocation failed");
        free(newNode);
        return;
    }

    // create a linklist
    if(head == NULL){
        head = newNode;
        tail = newNode;
    }else{
        tail->next = newNode;
        tail = newNode;
    }

    printf("task %d added\n" , id);

}

void PROCESS(){

    if(front == NULL){
        printf("\nNO TASKS TO PROCESS.\n");
        return;
    }

    struct Masterll* process = front->process;
    if(push(process) == 0){
        // memory allocation failed
        return;
    }

    dequeue();
    strcpy(process->status , "COMPLETED");

    printf("Processed %d %s\n", process->taskId , process->taskName );

}

void UNDO(){
    if(top == NULL){
        printf("NOTHING TO UNDO\n");
        return;
    }
    struct Masterll* temp = top->process;

    if(enqueue(temp) == 0){
        return;
    }

    pop();
    strcpy(temp->status ,"WAITING");
    printf("Undo successful: %d\n", temp->taskId);
    
}

void STATUS(int id){
    struct Masterll *temp = head;

    while(temp != NULL){
        if(temp->taskId == id){
            printf("%d %s %s\n" ,temp->taskId , temp->taskName,temp->status );
            return;
        }
        temp = temp->next;
    }
    printf("TASK NOT FOUND\n");

}

void display(){
    struct Masterll *temp = head;

    if(temp == NULL){
        printf("TASK NOT FOUND\n");
        return;
    }
    printf("Task Register :\n");
    while(temp != NULL){
        printf("%d %s %s\n", temp->taskId , temp->taskName , temp->status);
        temp = temp->next;
    }
}

void freeMemory(){
    // ll
    struct Masterll *temp = head;

    while(temp != NULL){
        struct Masterll *next = temp->next;
        free(temp);
        temp = next;
    }
    head = NULL;
    tail = NULL;

    // free queue 

    struct waitingQueue *q = front;

    while(q != NULL){
        struct waitingQueue *next = q->next;
        free(q);
        q = next;
    }
    front = NULL;
    rear = NULL;


    // free stack 

    struct stack *s = top;
    while(s != NULL){
        struct stack* next = s->next;
        free(s);
        s = next;
    }
    top = NULL;

}

void EXIT(){
    freeMemory();
    return ;
}

int main(){

    int c;
    scanf("%d" , &c);

    if(c < 1 || c > 200){
        printf("Invalid command.\n");
        return 0;
    }

    char command[30];

    int id;
    char name[31];

    for(int i = 0 ; i < c ; i++){
        scanf("%29s" , command);

        if(strcmp(command , "ADD") == 0){
            scanf("%d %30s" ,&id , name);
            ADD(id , name);
        }
        else if(strcmp(command , "PROCESS") == 0){
            PROCESS();
        }
        else if(strcmp(command , "UNDO") == 0){
            UNDO();
        }
        else if(strcmp(command , "STATUS") == 0){
            scanf("%d" , &id);
            STATUS(id);
        }

        else if(strcmp(command , "DISPLAY") == 0){
            display();
        }
        else if(strcmp(command , "EXIT") == 0){
            EXIT();
            return 0;
        }

    }
    freeMemory();
    return 0;
}