#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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

typedef struct myPtr{
  bool mark_flag;
  int data;
} myPtr;

void myPtr_init(myPtr* ptr, int data){
  ptr->mark_flag = false;
  ptr->data = data;
}

int main(){
  myPtr ptr;
  myPtr_init(&ptr, 10);

  printf("mark_flag: %d | data: %d\n", ptr.mark_flag, ptr.data);

  return 0;
}
