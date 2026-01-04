/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
C#, VB, Perl, Swift, Prolog, Javascript, Pascal, HTML, CSS, JS
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# define MAX 10000
# define MAX_HEAP 300
 
 struct graph
{
   int *label;
   int **data;
   int *edge;
   int *stop;
   char *status;
};
struct graph adj_matrix;
struct heap
{
   int *day;
   char *event;
   int *label;
};
struct heap head;
 int heapsize=0;
struct graph create_adj_matrix(int vertex,int edge);
void printarray(struct graph adj_matrix,int vertex);
struct heap create_heap(struct heap head);
void process_trans_SIR(int day,int vertex);

int rec_time();
int trans_time();
 
struct graph create_adj_matrix(int vertex,int edge)
{
     struct graph adj_matrix;
      adj_matrix.label = (int *)malloc(vertex*sizeof(int));
      adj_matrix.data = (int **)malloc(vertex*sizeof(int*));
      adj_matrix.status=(char *)malloc(vertex*sizeof(char));
      adj_matrix.edge=(int*)malloc(vertex*sizeof(int));
      adj_matrix.stop=(int*)malloc(vertex*sizeof(int));
      for(int i=0;i<vertex;i++)
      {
             
         adj_matrix.status[i]='S' ;
         adj_matrix.label[i] = i + 1; 
         adj_matrix.edge[i]=0;
         adj_matrix.stop[i]=rand()%edge;
         adj_matrix.data[i] = (int *)malloc(vertex*sizeof(int));
      }
      
      for (int i=0; i<vertex; ++i) 
      {         
         for (int j=0; j<vertex; ++j)
         {
            if (i<j)
            {
               adj_matrix.data[i][j]=rand()%2;
               adj_matrix.data[j][i]=adj_matrix.data[i][j];
               if(adj_matrix.data[i][j]==1)
               {
                  if(adj_matrix.edge[i]<adj_matrix.stop[j] && adj_matrix.edge[j]<adj_matrix.stop[j])
                  {
                     adj_matrix.data[i][j]=1;
                     adj_matrix.data[j][i]=1;
                     adj_matrix.edge[i]++;
                     adj_matrix.edge[j]++;
                  }
                  else
                  {
                     adj_matrix.data[i][j]=0;
                     adj_matrix.data[i][j]=0;
                  }
               }
               
            }
            
            if(i==j)
               adj_matrix.data[i][j]=0;
         }
     }
   //printarray(adj_matrix,vertex);
   return (adj_matrix);
}

void printarray(struct graph adj_matrix,int vertex)
{
   for(int i=0;i<100;i++)
   {
      for(int j=0;j<100;j++)
      {
         printf("%d ",adj_matrix.data[i][j]);         
      }
     printf("\n");
   }   
}

struct heap create_heap(struct heap head)
{
   struct heap heap;
   heap.day=(int *)(malloc(MAX_HEAP*sizeof(int)));
   heap.event=(char*)(malloc(MAX_HEAP*sizeof(char))) ;
   heap.label=(int*)(malloc(MAX_HEAP*sizeof(int)));
   return heap;
}

struct heap insert(struct heap heap,int day,char event,int label)
{   
   heapsize++;
   heap.day[heapsize]=day;
   heap.event[heapsize]=event;
   heap.label[heapsize]=label;
   int i=heapsize;
   while(i>0)
   {
      int parent= i/2;
      if(parent>0 && heap.day[parent]>heap.day[i])
      {
          struct heap t;
          t.day=heap.day[parent];
          t.event=heap.event[parent];
          t.label= heap.label[parent];
          heap.day[parent]=heap.day[i];
          heap.event[parent]=heap.event[i];
          heap.label[parent]=heap.label[i];
          heap.day[i]=t.day;
          heap.event[i]=t.event;
          heap.label[i]=t.label;     
      }
      i=parent;   
   }
   
   return (heap);
}

void heapify(struct heap head,int x)
{
	int largest = x ;
	int l = 2*x+1 ;
	int r = 2*x+2 ;
	
	if(l<heapsize && head.day[l] > head.day[largest])
	{
		largest = l ;
	}
	if(r<heapsize && head.day[r] > head.day[largest])
	{
		largest = r ;
	}
	if(largest != x)
	{
		int hday = head.day[x] ;
		char hevent = head.event[x] ;
		int hnode = head.label[x] ;
		head.day[x] = head.day[largest] ;
		head.event[x] = head.event[largest] ;
		head.label[x] = head.label[largest] ;
		head.day[largest] = hday ;
		head.event[largest] = hevent ;
		head.label[largest] = hnode ;
		heapify(head,largest) ;
	}
}

void delete(struct heap head)
{
	head.day[1] = head.day[heapsize-1] ;
	head.event[1] = head.event[heapsize-1] ;
	head.label[1] = head.label[heapsize-1] ;
	heapsize--;
	heapify(head,1);
}


void printheap(struct heap head)
{
   for(int i=0;i<5;i++)
   printf("\n%d,%c,%d\n",head.day[i],head.event[i],head.label[i]);
}

int rec_time()
{
   int i;
   int j=0;
   i=rand()%5;
   while(i!=0)
   {
      j++;
      i=rand()%5;
   }
   return j;
}

int trans_time()
{
   int i;
   int j=0;
   i=rand()%2;
   while(i!=0)
   {
      j++;
      i=rand()%2;
   }
   return j;
}

void find_trans_SIR(int n,int day,int x)
{
    n=n-1;
   if(adj_matrix.status[n]=='S')
   {	
      int y=trans_time();
      if(y<x)
      {
         head=insert(head,day+y,'T',n+1);
         //heapsize++;
      }
      
   }
}

void process_trans_SIR(int day,int vertex)
{

   int i=1;
   int n=adj_matrix.label[i];
   n=n-1;
   adj_matrix.status[n]='I';
   int x=rec_time(); 
   if(day+x<300)
   {
      head=insert(head,day+x,'R',n+1);
      heapsize++;
   } 
   for(int j=0;j<vertex;j++)
   {
      if(adj_matrix.data[n][j]==1)
      {
         find_trans_SIR(adj_matrix.label[j],day,x);
      }
   }
   
   
}

void process_rec_SIR(struct graph adj_matrix,int n)
{
   adj_matrix.status[n-1]='R';
}

void fast_SIR(struct heap head,struct graph adj_matrix,int day,int vertex)
{
   int i=1;
   int j=1;
   while( (j<=heapsize) && ((head.day[i]<day)||(head.day[i]==day)))
   {
      if(head.event[i]=='T')
      {
         if(adj_matrix.status[head.label[i]-1]=='S')
         {
            process_trans_SIR(day,vertex);
         }
      } 
      else
      {
         process_rec_SIR(adj_matrix,head.label[i]);
      }  
      delete(head);
      j++;
   }
   
}
int main()
{
   int vertex=random()%10000;
   //struct graph adj_matrix;
   //printf("%d",vertex);
   adj_matrix=create_adj_matrix(vertex,3000);
   //printarray(adj_matrix,vertex);
   //struct heap head;
   head=create_heap(head);
   head=insert(head,1,'T',4);
   head=insert(head,2,'T',4);
   head=insert(head,0,'S',3);
   //delete(head);
   printheap(head);
  /* for(int i=0;i<300;i++)
   {
      fast_SIR(head,adj_matrix,i+1,vertex);
      printf("day:%d",i+1);
   int k=0;
   for(int i=0;i<vertex;i++)
   {
      if(adj_matrix.status[i]=='S')
      {
          k++;
      }
      
   }
   printf("   infected:%d",k);
 
    int l=0;
   for(int i=0;i<vertex;i++)
   {
      if(adj_matrix.status[i]=='I')
      {
          l++;
      }
      
   }
   printf("   recovered:%d\n",l);
   }
   printf("\n");*/
   
   
}


