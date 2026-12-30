/* One compile flag selects the implementation: -DUSE_LIST */
#ifdef USE_LIST
#include "queue_list.c"
#else
#include "queue_array.c"
#endif
