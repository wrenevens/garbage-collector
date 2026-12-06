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


            1 sweep(start, end):
            <<2 scan ← start
              3 while scan < end
                4 if isMarked(scan)
                  5
                   unsetMarked(scan)
                  6 else free(scan)
                7 scan ← nextObject(scan)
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
myPtr* heap[MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC]; // to simulate the heap
int heap_end = 0; // the end pointer of heap 


void myPtr_init(myPtr* ptr, int data);
myPtr* myPtr_alloc();
myPtr* myPtr_create(int data);

void setMarked(myPtr* ptr);
bool isMarked(const myPtr* ptr);


void stack_init(Stack* st);
bool stack_push(Stack* st, myPtr* val);
void stack_display(const Stack* st);

void gc_start();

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
  printf("[myPtr_init] myPtr[addr%p] = data[%d]\n", ptr, data);
  ptr->mark_flag = false;
  ptr->data = data;
  ptr->size = 0;
  
  // initialize all values in NULL
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    ptr->children[i] = NULL;
  }
}

myPtr* myPtr_alloc(){
  if (object_cnt == MAX_OBJECT_COUNT_TO_TRIGGER_GC){
    printf("[myPtr_alloc] object_cnt reachs max\n");
    return NULL;
  }
  
  myPtr* temp = (myPtr*)malloc(sizeof(myPtr));
  if (temp != NULL){
    heap[]
    ++object_cnt;
  }
  return temp;
}

// to allocate space and create ptr
// TODO: this will be our entry to trigger Garbage Collector
// if this returns NULL, its an ERROR
myPtr* myPtr_create(int data){
  printf("[myPtr_create] create myPtr[%d]\n", data);
  myPtr* temp = myPtr_alloc();
  if (temp == NULL){
   gc_start(); // the garbage collector starts here 
   myPtr* temp = myPtr_alloc();
   if (temp == NULL){
     printf("\n================ OUT OF MEMORY =====================\n");
     return NULL;
   }
  }
  myPtr_init(temp, data);

  return temp;
}

// add a child to ptr
// not create anything
bool myPtr_add(myPtr* ptr, myPtr* child){
  printf("[myPtr_add] add myPtr[%d] to parent.myPtr[%d]\n", child->data, ptr->data);
  if (ptr->size == MAX_STACK_SIZE){
    return false;
  }
  ptr->children[ptr->size] = child;
  ++ptr->size;
}

// remove a child, and returns
myPtr* myPtr_remove(myPtr* ptr, int idx){
  printf("[myPtr_remove] remove ptr[%d] at index [i=%d]\n", ptr->data, idx);
  if (idx < 0 || idx >= ptr->size){
    return NULL;
  }
  --ptr->size; 
  return ptr->children[idx];
}

// when ends collect cycle, the mark_value rotate
void setMarked(myPtr* ptr){
  printf("[setMarked] myPtr[%d]: markValue[%d]\n", ptr->data, mark_value);
  ptr->mark_flag = mark_value;
}

// isMarked() will check whether mark_flag == mark_value -> YES MARKED
bool isMarked(const myPtr* ptr){
  printf("[isMarked] checking myPtr[%d].markflag[%d] == mark_value[%d]\n", ptr->data, ptr->mark_flag, mark_value);
  return ptr->mark_flag == mark_value;
}

// ==== stack implementation

void stack_display(const Stack* st){
  for (int i = 0; i < st->size; ++i){
    printf("st[%d] = %d | ", i, st->data[i]->data);
  }
  printf("\n"); 
}

void stack_init(Stack* st){
  st->size = 0;
  
  // initialize all values in NULL
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    st->data[i] = NULL; 
  }
  printf("[stack_init] initliaze stack");
}

bool stack_push(Stack* st, myPtr* val){
  if (st->size == MAX_STACK_SIZE){
    return false;
  }
  st->data[st->size] = val;
  ++st->size;
  printf("[stack_push] st.size[%d] ", st->size);
  stack_display(st);
  return true;
}

myPtr* stack_pop(Stack* st){
  if (st->size == 0){
    return NULL;
  }
  
  myPtr* result = st->data[st->size - 1];
  --st->size;

  printf("[stack_pop] st.size[%d]  ptr.data[%d] | ", st->size, result->data);
  stack_display(st);

  return result;
}


// ==== end of stack


// ==== mark implementation

// for simplicity, the nextObject() function is dismissed
// To get all children objects,
// we need to traverse through all elements inside the `children` array from `myPtr`
void mark(Stack* worklist){
  printf("\n === MARK()=== \n");
  while (worklist->size != 0){
    myPtr* ptr = stack_pop(worklist);
    for (int i = 0; i < MAX_STACK_SIZE; ++i){
      myPtr* child_ref = ptr->children[i];
      if (child_ref != NULL && !isMarked(child_ref)){
        setMarked(child_ref);
        stack_push(worklist, child_ref);
      }
    }
  }
}

void markFromRoots(myPtr* root){
  printf("\n === MARK_FROM_ROOTS ==== \n");
  setMarked(root);
  Stack worklist;
  stack_init(&worklist);
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    myPtr* ref = root->children[i];
    if (ref != NULL && !isMarked(ref)){
      printf("[markFromRoots] children[%d].data[%d] = %p\n", i, ref->data, ref);
      setMarked(ref);
      stack_push(&worklist, ref);
    }
  }

  mark(&worklist);
}

// ==== mark end

// ==== TRAVERSE BIT VALUE
void __recursive_display_mark_status(myPtr* root, int padding){
  if (root->size == 0){
    return;
  }
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    myPtr* ref = root->children[i];
    if (ref != NULL){
      for (int p_j = 0; p_j < padding; ++p_j) printf("\t");
      printf("myPtr[%d].mark_flag[%d]\n", ref->data, ref->mark_flag);
      __recursive_display_mark_status(ref, padding + 1);
    }
  }
}

void display_mark_status(myPtr* root, int padding){
  printf("\n======= MARK STATUS =======\n");
  __recursive_display_mark_status(root, padding);
}

// === 

// === 


// === GARBAGE COLLECTOR START
void gc_start(){
  
}

// === GARBAGE COLLECTOR END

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

int test_myPtr_Create_Add(){
  myPtr root;
  int pid = 0;

  myPtr_init(&root, pid++);
  
  myPtr* c1 = myPtr_create(pid++);
  myPtr* c2 = myPtr_create(pid++);

  myPtr_add(&root, c1);
  myPtr_add(c1, c2);


  free(c1);
  c1 = NULL;

  free(c2);
  c2 = NULL;

  return 0;
}

int main() {
  myPtr root;
  int pid = 0;

  myPtr_init(&root, pid++);
  myPtr* c1 = myPtr_create(pid++);
  myPtr* c2 = myPtr_create(pid++);

  myPtr_add(&root, c1);
  myPtr_add(&root, c2);

  markFromRoots(&root);
  
  display_mark_status(&root, 0);

  free(c1);
  free(c2);

  return 0;
}
