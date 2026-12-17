#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define M 2000

struct Node{
    int key;
    int frequency;
};

struct Node *hashTable[M];

int hashFunction(int key){
    int index = key % M;
    return index;
}

void insert(int pId){
    int index = hashFunction(pId);

    for(int i = 0 ; i < M ; i++){
        int newIndex = (index + i) % M;

        if(hashTable[newIndex] != NULL){
            // check ki id bhe product id kai same h kya
            if(hashTable[newIndex]->key == pId){
                hashTable[newIndex]->frequency++;
                return;
            }
        }
        else{
            struct Node* newNode = malloc(sizeof(struct Node));

            if(newNode == NULL){
                printf("Memory allocation failed.\n");
                return;
            }
            newNode->key = pId;
            newNode->frequency = 1;
          

            hashTable[newIndex] = newNode;
            return;
        }

    }

    printf("Hash Table is full.\n");
}

int search(int key){
    int index = hashFunction(key);
    for(int i = 0 ; i < M ; i++){
        int newIndex = (index + i) % M;

        // product id not found
        if(hashTable[newIndex] == NULL){
            return -1;
        }

        if(hashTable[newIndex]->key == key){
            return hashTable[newIndex]->frequency;
        }
    }
    return -1;
}

void findMostFrequent(){
    int maxFrequency = 0;
    int productId = -1;

    for(int i = 0 ; i < M ; i++){
        if(hashTable[i] != NULL){
            if(hashTable[i]->frequency > maxFrequency){
                maxFrequency = hashTable[i]->frequency;
                productId = hashTable[i]->key;
            }
            else if(hashTable[i]->frequency == maxFrequency
            && hashTable[i]->key < productId){
                productId = hashTable[i]->key;

            }
        }
    }
    if(productId == -1){
        printf("Inventory is empty\n");
    }else{
        printf("\nMost Frequent product:%d %d \n" , productId , maxFrequency);
    }
}

void display(){

    struct Node* temp[M];

    // copy all values to temprary pointer
    int count = 0;

    for(int i = 0 ; i < M ; i++){
        if(hashTable[i] != NULL){
            temp[count] = hashTable[i];
            count++;
        }
    }

    // sort according to the product id
    // use bubble sort

    for(int i = 0 ; i < count-1 ; i++){
        for(int j = 0 ; j < count - i - 1 ; j++){
            if(temp[j]->key > temp[j+1]->key ){
                struct Node* swap = temp[j];
                temp[j] = temp[j+1];
                temp[j+1] = swap;
            }
        }
    }

    // display

    printf("\nProducts are :\n");
    for(int i = 0 ; i < count ; i++){
        printf(" (%d %d) " , temp[i]->key , temp[i]->frequency);
    }
}

void freeMemory(){
    for(int i = 0 ; i < M ; i++){
        if(hashTable[i] != NULL){
            free(hashTable[i] );
            hashTable[i] = NULL;
        }
    }
}

int main(){
    int N ;
    printf("Enter the no. of product scanned :");
    scanf("%d" , &N);

    if(N < 0 ){
        printf("Invalid input\n");
        return 0;
    }


    // initilize hashTable
    for(int i = 0 ; i < M ; i++){
        hashTable[i] = NULL;
    }

    int productId;
    printf("Enter products :\n");
    for(int i = 0 ; i < N ; i++){
        scanf("%d" , &productId);
        insert(productId);
    }

    int Q;
    printf("enter No. of search queries:\n");
    scanf("%d" , &Q);

    if(Q < 0){
        printf("Invalid query count\n");
        freeMemory();
        return 0;
    }

    
    int pidQuery;
    for(int i = 0 ; i < Q ; i++){
        scanf("%d" , &pidQuery);
        int result = search(pidQuery);

        if(result == -1){
            printf("product not found.\n");
        }else{
            printf("%d\n" , result);
        }
    }

    findMostFrequent();
    display();
    freeMemory();

    return 0;
}