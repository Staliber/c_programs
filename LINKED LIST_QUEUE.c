PROGRAM: 

#include<stdio.h>
#include<stdlib.h>
//To define node structure 
struct Node
{
int data; 
struct Node* next;
}; 
//Front and Rear pointers for Queue 
struct Node*front=NULL; 
struct Node*rear=NULL;  

//Function to enqueue(insert element) 
void enqueue(int value)
{ 
struct Node*newNode=(struct Node*)malloc(sizeof(struct Node)); 
if(!newNode) 
{ 
 printf("Heap overflow! cannot insert%d",value); 
 return; 
 } 
 newNode->data=value; 
 newNode->next=NULL; 
 
 if(rear==NULL) 
 {//Queue is empty
 front=rear=newNode; 
 } 
 else 
 { 
 rear->next=newNode; 
 rear=newNode; 
 } 
 printf("%d enqueued to queue\n",value); 
 } 
 //Function to peek elements 
 void peek() 
 { 
 if(front==NULL) 
 { 
 printf("Queue is empty\n");
 return; 
 } 
 printf("Front element:%d\n",front->data);
 }
 
 //Function to dequeue(remove element) 
 void dequeue()
 { 
 if(front==NULL)
 { 
 printf("Queue underflow!Nothing to dequeue\n"); 
 return; 
 } 
 struct Node*temp=front; 
 printf("%d dequeued from queue\n",temp->data); 
 front=front->next; 
 if(front==NULL)//if queue becomes empty 
 rear=NULL;
 free(temp); 
 } 
 //Fucntion to display the queue 
 void display()
 { 
 if(front==NULL) 
 { 
 printf("Queue is empty\n");
 return; 
 } 
 struct Node*temp=front; 
 printf("Queue elements:"); 
 while(temp!=NULL)
 { 
 printf("%d ",temp->data); 
 temp=temp->next; 
 } 
 printf("\n");
 } 
 //main function with menu 
 int main()
 { 
 int choice,value; 
 while(1) 
 { 
  printf("\n--Queue Menu---\n"); 
  printf("1.Enqueue\n2.Dequeue\n3.peek\n4.Display\n5.Exit\n"); 
  printf("Enter Choice:");
  scanf("%d",&choice);
  
  switch(choice)
  { 
   case 1: 
          printf("Enter value to enqueue: "); 
          scanf("%d",&value); 
          enqueue(value);
          break; 
   case 2:
          dequeue();
          break; 
   case 3: 
          peek(); 
          break; 
   case 4: 
          display(); 
          break; 
   case 5: 
          printf("Exiting..\n");
          exit(0);
   default: 
          printf("invalide choice Try again.\n"); 
          } 
         }
        return 0; 
     }                                            
          
