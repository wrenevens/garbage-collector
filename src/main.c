#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_STACK_SIZE 999
#define MAX_OBJECT_COUNT_TO_TRIGGER_GC 20
/*
   automatic memory management has 3 main tasks:
   - allocate
   - identify liveness
   - collect space

   the algorithm:
  
   New():
    ref <- alloc()
    if ref == NULL:
      collect()
      ref <- alloc()
      if ref == NULL:
        error "OUT OF MEMORY"
    return ref

    atomic collect():
      markFromRoots()
      sweep(HeapStart, HeapEnd)

    markFromRoots():
      worklist <- empty
      for each child_ptr in Roots:
        ref <- child_ptr
        if ref != NULL && not isMarked(ref):
          setMarked(ref)
          add(worklist, ref)
      mark()

    mark():
      while not isEmpty(worklist):
        ref <- remove(worklist)
        for each child_ptr in Pointers(ref):
          if child_ptr != NULL && not isMarked(child_ptr):
            setMarked(child_ptr);
            add(worklist, child_ptr)
*/


/*
   myPtr root -> [child1, child2, ... childN]
   child A -> [childAA, childAB,....]

// simulation code: 
    // to simulate the HEAP SIZE
   int object_cnt = 0; 
  #define MAX_OBJECT_COUNT_TO_TRIGGER_GC 20;

   // Add child to root
   int data = 10;
   myPtr_add(root, myPtr_create(data));
  
   // create triggers GC when OUT OF MEMORY
   myPtr* myPtr_create(int data){
    myPtr* result = myPtr_alloc();
    if (result == NULL) {
      gc_start(); // the garbage collector starts here
    }
   }

   myPtr* myPtr_alloc(){
    if (object_cnt == MAX_OBJECT_COUNT_TO_TRIGGER_GC){
     return NULL;
    }
    myPtr* temp = (myPtr*)malloc(sizeof(myPtr));
    object_cnt += (int)(temp != NULL));
    return temp;
   }
*/

typedef struct myPtr myPtr;
typedef struct Stack Stack;

bool mark_value = true; // for rotating sense of mark bit after a gc cycle
int object_cnt = 0; // to track, simulate the OUT OF MEMORY event

void myPtr_init(myPtr* ptr, int data);

void setMarked(myPtr* ptr);
bool isMarked(const myPtr* ptr);


void stack_init(Stack* st);
bool stack_push(Stack* st, myPtr* val);
void stack_display(const Stack* st);


// ==== stack implementation
struct Stack{
  myPtr* data[MAX_STACK_SIZE];
  int size;
};

// ==== end of stack



// its not pointer
// its Peter - my imaginary friend
struct myPtr{
  bool mark_flag;
  int data;

  myPtr* children[MAX_STACK_SIZE];
  int size;
};

void myPtr_init(myPtr* ptr, int data){
  ptr->mark_flag = false;
  ptr->data = data;
  ptr->size = 0;
  
  // initialize all values in NULL
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    ptr->children[i] = NULL;
  }
}

// to allocate space and create ptr
// TODO: this will be our entry to trigger Garbage Collector
myPtr* myPtr_create(int data){
  myPtr* temp = (myPtr*)malloc(sizeof(myPtr));
  myPtr_init(temp, data);

  return temp;
}

// add a child to ptr
// not create anything
bool myPtr_add(myPtr* ptr, myPtr* child){
  if (ptr->size == MAX_STACK_SIZE){
    return false;
  }
  ptr->children[ptr->size] = child;
  --ptr->size;
}

// remove a child, and returns
myPtr* myPtr_remove(myPtr* ptr, int idx){
  if (idx < 0 || idx >= ptr->size){
    return NULL;
  }

  return ptr->children[idx];
}

// when ends collect cycle, the mark_value rotate
void setMarked(myPtr* ptr){
  ptr->mark_flag = mark_value;
}

// isMarked() will check whether mark_flag == mark_value -> YES MARKED
bool isMarked(const myPtr* ptr){
  return ptr->mark_flag == mark_value;
}

// ==== stack implementation
void stack_init(Stack* st){
  st->size = 0;
  
  // initialize all values in NULL
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    st->data[i] = NULL; 
  }
}

bool stack_push(Stack* st, myPtr* val){
  if (st->size == MAX_STACK_SIZE){
    return false;
  }
  st->data[st->size] = val;
  ++st->size;
  return true;
}

myPtr* stack_pop(Stack* st){
  if (st->size == 0){
    return NULL;
  }
  --st->size;
  return st->data[st->size - 1];
}

void stack_display(const Stack* st){
  for (int i = 0; i < st->size; ++i){
    printf("st[%d] = %d | ", i, st->data[i]->data);
  }
  printf("\n"); 
}
// ==== end of stack


// ==== mark implementation

// for simplicity, the nextObject() function is dismissed
// To get all children objects,
// we need to traverse through all elements inside the `children` array from `myPtr`
void mark(Stack* worklist){
  while (worklist->size != 0){
    myPtr* ptr = stack_pop(worklist);
    myPtr* begin = (ptr->st).data;
    myPtr* end = begin + (ptr->st).size;
    for (myPtr* it = begin; it != end; ++it){

    }
  }
}

// ==== mark end

int test_setMarked_markValue(){
  myPtr ptr;
  int data = 10;
  printf("DATA VALUE: %d", data);
  myPtr_init(&ptr, data);

  printf("mark_flag: %d | data: %d\n", ptr.mark_flag, ptr.data);
  setMarked(&ptr);
  printf("mark_flag: %d | data: %d\n", ptr.mark_flag, ptr.data);
  setMarked(&ptr);
  printf("mark_flag: %d | data: %d\n | mark_value: %d | isMarked: %d", ptr.mark_flag, ptr.data, mark_value, isMarked(&ptr));
  return 0;
}

int test_Stack_Init_Push(){
  Stack st;
  
  myPtr ptr1;
  myPtr ptr2;
  myPtr ptr3;
  
  myPtr_init(&ptr1, 10);
  printf("ptr1 init\n");
  myPtr_init(&ptr2, 30);
  printf("ptr2 init\n");
  myPtr_init(&ptr3, 40);
  printf("ptr3 init\n");

  stack_init(&st);
  stack_push(&st, &ptr1);
  printf("ptr1\n");
  stack_push(&st, &ptr2);
  printf("ptr2\n");
  stack_push(&st, &ptr3);
  printf("ptr3\n");
  //
  stack_display(&st);
  //
  return 0;
}

int main(){
  
  return 0;
}


