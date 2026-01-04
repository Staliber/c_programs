PROGRAM: 

#include<stdio.h>
#include<stdlib.h>
//To define node structure 
struct Node
{
int data; 
struct Node* next;
}; 
//Top of the stack 
struct Node* top=NULL; 

//Function to push elements into stack 
void push(int value)
{ 
struct Node* newNode=(struct Node*)malloc(sizeof(struct Node)); 
if(!newNode)//to check if Malloc is null or memory allocation failed
{ 
printf("Heap Overflow!Cannot push%d\n",value);
return; 
} 
newNode->data=value; 
newNode->next=top;//new node points to previous top 
top=newNode; //update top 
printf("%d pushed into stack\n",value); 
} 
//function to pop element from stack 
void pop()
{ 
if(top==NULL)
{ 
printf("stack underflow!Nothing to pop\n");
return;
} 
struct Node*temp=top; 
printf("%d popped from stack\n",temp->data); 
top=top->next;//move top to next node 
free(temp);//free memory 
} 
//Function to peek at top element 
void peek() 
{ 
if(top==NULL)
{ 
printf("stack is empty\n"); 
return;
} 
printf("top element %d\n",top->data); 
} 
//funtion to display stack 
void display()
{ 
if(top==NULL) 
{
printf("stack is empty\n");
return; 
} 
struct Node*temp=top; 
printf("Stack elements:"); 
while(temp!=NULL) 
{ 
printf("%d ",temp->data); 
temp=temp->next; 
} 
printf("\n"); 
} 

//Main function with menu 
int main(){ 
int choice,value; 
while(1){ 
printf("\n--Stack Menu--\n");
printf("1.Push\n2.Pop\n3.Peek\n4.Display\n5.Exit\n");
printf("Enter choice:");
scanf("%d",&choice);

switch(choice)
{ 
case 1: 
	   printf("Enter value to push:"); 
	   scanf("%d",&value); 
	   push(value); 
	   break; 
case 2: 
       pop(); 
       break; 
case 3: 
       peek(); 
       break; 
case 4: 
       display(); 
       break;
case 5: 
       printf("exiting..\n"); 
       exit(0); 
default: 
       printf("invalid choice! Try again\n"); 
       }
      } 
     return 0; 
   } 

OUTPUT 

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:1
Enter value to push:10
10 pushed into stack

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:1
Enter value to push:20
20 pushed into stack

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:1
Enter value to push:30
30 pushed into stack

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:3
top element 30

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:4
Stack elements:30 20 10 

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:2
30 popped from stack

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:4
Stack elements:20 10 

--Stack Menu--
1.Push
2.Pop
3.Peek
4.Display
5.Exit
Enter choice:5
exiting..


=== Code Execution Successful ===         
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
       
               
              
                     	   

