#include<stdio.h>
#include<stdlib.h>
#define SIZE 20//Maximum size of stack 
int stack[SIZE];//array declartion 
int top=-1; 
//Function to push an element onto the stack 
void push(int value) 
{ 
if(top>=SIZE-1) 
{ 
printf("Stack Overflow! Cannot push%d",value); 
} 
else
{ 
top++; 
stack[top]=value; 
printf("%d pushed to stack.\n",value);
} 
} 

//function to pop an element from the stack 
void pop(){
if(top==-1){ 
printf("Stack Underflow! Nothing to pop.\n"); 
} 
else
{ 
printf("%d popped from stack.\n",stack[top]); 
top--; 
} 
} 
//Function to display the stack
void display() 
{ 
if(top==-1)
{ 
printf("stack is empty.\n"); 
} 
else 
{ 
printf("stack elements: "); 
for(int i=top;i>=0;i--)
{ 
printf("%d ",stack[i]);
} 
printf("\n"); 
} 
} 
int main() 
{ 
int choice,value; 
while(1)//loop forever until you manually break out of the loop 
{ 
printf("1.Push\n2.Pop\n3.Display\n4.Exit\n"); 
printf("Enter your Choice:"); 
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
       display();
       break; 
case 4: 
       printf("Exiting..\n"); 
       exit(0); 
default: 
        printf("invalid choice! Try again.\n"); 
        
        }
       }
      return 0;
     }                                     
       






























