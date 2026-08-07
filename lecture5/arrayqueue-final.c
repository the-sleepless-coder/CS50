#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_CAPACITY 5


typedef struct
{
    int front;
    int rear;
    int items[MAX_CAPACITY];
    int size;
}queue_plain;

typedef struct
{
    int front;
    int rear;
    int *items;
    int size;
    int capacity;
}queue;

int grow(queue *q);

void init(queue* q)
{
    // capacity에 해당하는 만큼의 메모리를 items에 할당해준다.
    q->capacity = MAX_CAPACITY;
    int* arr = malloc( sizeof(int) * q->capacity );
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    q->items = arr; 
}

bool is_full(queue* q)
{
    // 정확하게 맞는지로 체크하면 안되지.
    return q->size == q->capacity;
}

bool is_empty(queue *q)
{
    return q->size == 0;
}

void enqueue(queue* q, int value)
{
    // 꽉 찼으면 동적으로 메모리 할당해주자.
    if(is_full(q))
    {
        printf("Queue is full!\n");
        
        return ;
    }

    // MAX_CAPACITY를 넘어가면 가비지 밸류를 건드림.
    // 오류 처리
    int rear = q->rear;
    if(rear==MAX_CAPACITY)
    {
        printf("Queue Rear Index Out of bounds\n");
        return ;
    }
    q->items[rear] = value;
    int added_value = q->items[rear];

    q->rear++;
    q->size++;
    
    printf("Queue: %d\n", added_value);  
}

// pull 방식으로 dequeue를 진행한다.
void dequeue_pull(queue *q)
{
    int* items_arr = q->items;

    int front = q->front;
    int rear = q-> rear;

    int pull_num = 0;
    // 한칸씩 앞으로 당기는 방식으로 dequeue를 진행한다.
    for(int i=front; i<rear; i++)
    {
        items_arr[i] = items_arr[i+1];
        pull_num++;
    }

    q->rear--;
    q->size--;
    
    printf("pull num: %d\n", pull_num);

}

// circular방식으로 enqueue
void enqueue_circ(queue *q, int val)
{
    if(is_full(q))
    {
        printf("Allocating additional memory!\n");
        // grow에 실패했을 때만 리턴
        if(grow(q)!=0) return;
    }

    int rear = q->rear;

    // modular방식으로 해서 인덱스가 큐를 넘어가더라도,
    // 원형으로 한바퀴 돌아서 원소를 추가한다.
    int *items_arr = q->items;
    items_arr[rear] = val;

    q->rear = (rear+1) % q->capacity;
    q->size++;
}

// circular방식으로 dequeue
int dequeue_circ(queue* q)
{
    if(is_empty(q))
    {
        printf("Queue is Empty!\n");
        return 1;
    }

    int dequeued = q->items[q->front];

    q -> front = (q->front + 1 ) % q->capacity; 
    
    q->size--;

    return dequeued;
}

// 동적할당을 통해 추가적인 메모리 공간을 할당해준다.
int grow(queue * q)
{
    // 최대 capacity에 도달했을 때, 2베의 크기를 가진 배열을 동적할당 해준다. 
    int new_cap = q->capacity * 2;
    int* new_array = malloc(sizeof(int) * new_cap);
    if(new_array == NULL)
    {
        printf("Failed to allocate memory!\n");
        return 1;
    }

    // 기존 배열에 있는 원소를, 0-idx기준으로 새로운 배열로 옮겨준다.
    int front = q->front;
    int rear = q->rear + q->capacity;
    for(int i = 0; i < q->size; i++)
    {
        int old_idx = (front+i) % q->capacity;
        new_array[i] = q->items[old_idx];
    }

    // 기존 배열을 free해주고, 새로운 배열의 포인터를 할당해준다.
    free(q->items);
    
    q->items = new_array;
    q->front = 0;
    q->rear = q->size;
    q->capacity = new_cap;

    return 0;
}

int dequeue(queue *q)
{
    if(is_empty(q))
    {
        printf("Queue is Empty!\n");   
        return 1;
    }

    // MAX_CAPACITY를 넘어가면 가비지 밸류를 건드림.
    // 오류 처리
    int front = q->front;   
    if(front==MAX_CAPACITY)
    {
        printf("Queue Front Index out of bounds\n");
        return 1;
    }  
    int dequeued = q->items[front];
    printf("Dequeued: %d\n", dequeued);

    q->front++;
    q->size--;

    return dequeued;
}

// 당연히 front ~ rear사이의 인덱스만 출력해야 한다.
// circular 방식일 때 출력을 어떻게 해야하지?
void print_elements(queue *q)
{
    // Circular index에서 인덱스 관리를 위한 MAX_CAPACITY 기준 modular방식으로 처리.
    int size = q->size;
    int front = q->front;

    if(size==0) printf("Nothing to print: Queue is Empty!");

    printf("Elements: ");

    for(int i = 0; i < q->size; i++)
    {
        int idx = (front+i) % q->capacity;
        printf("%d " , q->items[idx]);
    }
    printf("\n");

}

int main(void)
{
    // queue에 대한 변수 선언.
    // q변수에 대한 주소 제공.
    queue q;
    init(&q);

    enqueue_circ(&q, 1);
    enqueue_circ(&q, 2);
    enqueue_circ(&q, 3);
    enqueue_circ(&q, 4);
    enqueue_circ(&q, 5);
    print_elements(&q);
    
    dequeue_circ(&q);
    dequeue_circ(&q);
    dequeue_circ(&q);
    
    print_elements(&q);
    
    // garbage value를 건드림.
    // idx를 넘어가게 되면 구조체 내 다른 변수를 참조함.
    enqueue_circ(&q, 100);
    enqueue_circ(&q, 99);
    enqueue_circ(&q, 98);
    enqueue_circ(&q, 97);
    enqueue_circ(&q, 96);
    enqueue_circ(&q, 95);
    

    print_elements(&q);
    
    return 0;
}