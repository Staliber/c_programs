#include<stdio.h> 
#define SIZE 8////universe size(0 to 7) 

//Function to display set elements 
void displayelements(int set[])
{ 
 printf("{"); 
 for(int i=0;i<SIZE;i++) 
 {
  if(set[i]==1) 
  { 
   printf("%d",i);
  } 
 } 
printf("}"); 
}    
//Function to display bitstring 
void displaybitstring(int set[]) 
{ 
 printf("["); 
 for (int i=SIZE-1;i>=0;i--) //printf fromn MSb to LSB 
{ 
 printf("%d",set[i]); 
} 
printf("]"); 
} 
//Union 
void setunion(int set1[],int set2[],int result[])
{ 
 for(int i=0;i<SIZE;i++) 
  { 
   result[i]=set1[i]|set2[i];
  } 
} 
//Intersection  
void setintersection(int set1[],int set2[],int result[]) 
{ 
 for(int i=0;i<SIZE;i++) 
 { 
  result[i]=set1[i]&set2[i]; 
 } 
} 
//Difference 
void setdifference(int set1[],int set2[],int result[])
{ 
 for(int i=0;i<SIZE;i++) 
 { 
  result[i]=set1[i] & (!set2[i]); 
 } 
} 
//display both forms 
void displayset(int set[]) 
{ 
 displayelements(set); 
 displaybitstring(set); 
 printf("\n");
} 
int main() 
{ 
 int setA[SIZE]={0}; 
 int setB[SIZE]={0}; 
 int result[SIZE]={0}; 
 int n,elem; 
 //input set A
 printf("Enter number of elemets in Set A: ");
 scanf("%d",&n); 
 printf("Enter elements (0-%d) for Set A: ",SIZE - 1);   
 for(int i=0;i<n;i++) 
 { 
  scanf("%d",&elem); 
  setA[elem]=1; 
 } 
 //input set B 
 printf("Enter number of elemets in Set B: ");
 scanf("%d",&n); 
 printf("Enter elements (0-%d) for Set B: ",SIZE - 1);   
 for(int i=0;i<n;i++) 
 { 
  scanf("%d",&elem); 
  setB[elem]=1; 
 }
 //Display sets 
 printf("\nSet A= ");
 displayset(setA); 
 printf("Set B ="); 
 displayset(setB); 
 //Union 
 setunion(setA,setB,result); 
 printf("\nA ∪ B = "); 
 displayset(result); 
 //Intersection 
 setintersection(setA,setB,result); 
 printf("A ∩ B= "); 
 displayset(result); 
 //Difference A-B 
 setdifference(setA,setB,result); 
 printf("A - B= "); 
 displayset(result);
 
 return 0; 
 
} 
 
