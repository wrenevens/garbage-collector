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
int heap_cur = 0; // the cur pointer of heap, using for allocating 

bool update_cur(myPtr** arr, const int arr_size, int* cur);

void update_heap_cur();
void init_heap();
myPtr* alloc_myPtr();
void free_myPtr(myPtr** ptr);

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

  int cur; 
};

void myPtr_init(myPtr* ptr, int data){
  printf("[myPtr_init] myPtr[addr%p] = data[%d]\n", ptr, data);
  ptr->mark_flag = false;
  ptr->data = data;
  ptr->size = 0;

  ptr->cur = 0;
  
  // initialize all values in NULL
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    ptr->children[i] = NULL;
  }
}

// legacy code: was the abstraction layer for checking obj_cnt, now its just calling the alloc_myPtr()
// for simulating heap
myPtr* myPtr_alloc(){
  myPtr* temp = alloc_myPtr();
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
  // 1. find the free slot to add
  bool result = update_cur(ptr->children, MAX_STACK_SIZE, &ptr->cur);
  // 2. if no free slot, return false
  if (!result){
    printf("[myPtr_add] parent.myPtr[%d] CAN'T HAVE child.myPtr[%d]\n", ptr->data, child->data);
    return false;
  }
  
  //3. If have free slot, add, return true
  ptr->children[ptr->cur] = child;
  ++ptr->size;

  return true;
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

// == HEAP implementation

bool update_cur(myPtr** arr, const int arr_size, int* cur){
  // right scanning from heap_cur
  for (int i = *cur; i < arr_size; ++i){
    if (arr[i] == NULL){
      printf("[update_cur][right] found free slot at idx[%d]\n", i);
      *cur = i;
      return true;
    }
  }
  // left scanning from start
  for (int i = 0; i < *cur; ++i){
    if (arr[i] == NULL){
      printf("[update_cur][left] found free slot at idx[%d]\n", i);
      *cur = i;
      return true;
    }
  }
  printf("[update_cur] can't found any free slot\n");
  *cur = MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC;
  return false;
}

void init_heap(){
  for (int i = 0; i < MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC; ++i){
    heap[i] = NULL;
  }
}

// update heap cur at the first empty slot on heap
void update_heap_cur(){
  printf("===[update_heap_cur]\n");
  update_cur(heap, MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC, &heap_cur);
}

// the abstraction for malloc and simulated heap
myPtr* alloc_myPtr(){
  // 1. Check if the object cnt is not at limit
  if (object_cnt == MAX_OBJECT_COUNT_TO_TRIGGER_GC){
    printf("[alloc_myPtr] OUT OF MEMORY\n");
    return NULL; 
  } 
  
  // 2. malloc the object
  myPtr* ptr = (myPtr*)malloc(sizeof(myPtr));
  if (ptr == NULL){
    return NULL;
  }
  
  // 3. finding empty slot inside heap
  update_heap_cur();
  
  // 4. check if the heap cur status is valid
  if (heap_cur >= MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC || heap_cur < 0){
    printf("[alloc_myPtr] invalid heap_cur\n");
    free(ptr);
    return NULL;
  }
  
  // 5. add the object to heap
  heap[heap_cur] = ptr;
  // 6. increase object cnt
  ++object_cnt;
  return ptr;
}

// free the requested ptr on heap and set its to NULL
void free_myPtr(myPtr** ptr){
  if (ptr == NULL || *ptr == NULL){
    printf("[free_myPtr] the ptr is NULL or the *ptr is NULL\n");
    return;
  }
  const int size = MAX_STACK_SIZE * MAX_OBJECT_COUNT_TO_TRIGGER_GC;
  bool found_flag = false;
  for (int i = 0; i < size; ++i){
    if (*ptr == heap[i]){
      printf("[free_myPtr] heap.free[%d] for myPtr[%p].data[%d]\n", i, *ptr, (*ptr)->data);
      if (!found_flag){
        free(heap[i]);
      }
      found_flag = true;
      heap[i] = NULL;
    }
  }
  
  // heap may have more than one ptrs points to the same requested ptr
  if (found_flag){
    *ptr = NULL;
    return;
  }

  printf("[free_myPtr] CAN'T FOUND myPtr[%d] ON HEAP\n", (*ptr)->data);
  free(*ptr);
}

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

int test_heap_add_free() {
  myPtr root;
  int pid = 0;

  myPtr_init(&root, pid++);
  myPtr* c1 = myPtr_create(pid++);
  myPtr* c2 = myPtr_create(pid++);

  myPtr_add(&root, c1);
  myPtr_add(&root, c2);

  markFromRoots(&root);
  
  display_mark_status(&root, 0);
  
  free_myPtr(&c1);
  free_myPtr(&c2);

  return 0;
}

void recursive_free(myPtr** root){  
  for (int i = 0; i < MAX_STACK_SIZE; ++i){
    if ((*root)->children[i] == NULL){
      continue;
    }
    recursive_free(&((*root)->children[i]));
    if ((*root)->children[i] == NULL){
      --(*root)->size;
    }
  }

  free_myPtr(root);
}

int main() {
 int pid = 0;
 myPtr* root = myPtr_create(pid++);

 myPtr* ref = root;
 for (int i = 0; i < MAX_OBJECT_COUNT_TO_TRIGGER_GC - 1; ++i){
   myPtr_add(ref, myPtr_create(pid++));
   if (pid % 2 == 0){
     ref = ref->children[0];
   }
 }

 markFromRoots(root);
 display_mark_status(root, 0);
 
 ref = root;
 recursive_free(&ref);
 return 0;
}
