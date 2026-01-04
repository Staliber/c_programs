#include<stdio.h> 
#define MAX 100 
int parent[MAX]; 
int rank[MAX]; 
//Create n disjoint sets 
void makeSet(int n) 
{ 
 for(int i=0;i<n;i++) 
 {  
 	parent[i]=i; 
 	rank[i]=0; 
  } 
}  	 
//Find representative (with path compression) 
int find(int x) 
{ 
 if (parent[x]!=x) 
     parent[x]=find(parent[x]); 
 return parent[x]; 
 } 
 //union of two sets(by rank) 
 void unionSets(int x,int y) 
 { 
  int rootx=find(x); 
  int rooty=find(y); 
  
  if(rootx==rooty) 
  return; 
  if(rank[rootx]<rank[rooty]) 
  { 
   parent[rootx]=rooty; 
  } 
  else if(rank[rootx]>rank[rooty]) 
  { 
   parent[rooty]=rootx; 
  } 
   else 
  { 
   parent[rooty]=rootx; 
   rank[rootx]++; 
  }  
 } 
 //Display current parent array 
   void displaySets(int n) 
   { 
    printf("\nElement:"); 
    for (int i=0;i<n;i++) 
       printf("%d",i);  
     
    printf("\nparent: "); 
    for(int i=0;i<n;i++)
    printf("%d",parent[i]); 
    printf("\n"); 
   } 
 int main() 
 { 
  int n,choice,x,y; 
  printf("Enter number of elements: "); 
  scanf("%d",&n); 
  makeSet(n); 
  printf("\n Disjoint sets created for %d elemets(0 to %d)\n",n,n-1); 
  while(1) 
  { 
   printf("\n===MENU===\n"); 
   printf("1.Union of two sets\n"); 
   printf("2.Find representative of an element\n"); 
   printf("3.Display sets\n"); 
   printf("4.Exit\n"); 
   printf("Enter your choice : ");
   scanf("%d",&choice); 
   switch(choice) 
   { 
    case 1: 
           printf("Enter two elemets to union: "); 
           scanf("%d %d",&x,&y); 
           if(x>= n || y>=n) 
           { 
            printf("Invalid elements! Must be between 0 and %d\n",n-1); 
            break; 
           } 
           unionSets(x,y); 
           printf("Union(%d,%d)performed \n",x,y); 
           break;  
           
     case 2: 
            printf("Enter a element to find its representative: "); 
            scanf("%d",&x); 
            if(x>=n) 
            { 
             printf("Invalid element! Must be between 0 and %d\n",n-1); 
             break; 
            } 
            printf("Representative of %d is %d\n",x,find(x)); 
            break; 
            
     case 3: 
            displaySets(n); 
            break; 
     case 4: 
            printf("Exiting...\n"); 
            return 0; 
     default: 
             printf("invalid choice!please try again\n"); 
           }                       
     } 
 }
