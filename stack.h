#pragma once

typedef double stackElem_t;

#define STACK_DEBUG

#ifdef STACK_DEBUG
#define ON_DBG(...) __VA_ARGS__
#else
#define ON_DBG(...)
#endif

enum wrongs 
{
    WRONG_ALL_OK,
    WRONG_OVERFLOW,
    WRONG_UNDERFLOW,
    WRONG_POIZON_BEFORE_END,
    WRONG_STACK_NULL,
    WRONG_DATA_NULL,
    WRONG_USE_AFTER_FREE,
    WRONG_BAD_TYPE,
    WRONG_DEAD_CANARY,
    WRONG_DEAD_HASH
};

struct stacks_t 
{
    stackElem_t         canary_stk1;

    #ifdef STACK_DEBUG
    const char*         file;
    const char*         name;
    int                 line;
    #endif

    stackElem_t*        data;
    stackElem_t*        info;
    int                 size;
    int                 capacity;

    unsigned long long  hash_data;
    unsigned long long  hash_struct;

    stackElem_t         canary_stk2;
};


const stackElem_t CANARY1  = 0xC0FFEE;
const stackElem_t CANARY2  = 0xEB1DEDA;
const stackElem_t CANARY3  = 0xC0FFEEBAD;
const stackElem_t CANARY4  = 0xDED;
const stackElem_t EPS      = 1e-6;

const char* const FILE_TXT = "stack_log.txt";

#define ASSERT_OK(stk)            assert(stackVerify(stk) == WRONG_ALL_OK)
#define POIZON                    NAN
#define STACK_INIT(stk, capacity) stackInit(&stk, capacity ON_DBG(, __FILE__, #stk, __LINE__))



wrongs              stackPush       (stacks_t* stk, stackElem_t elem);
wrongs              stackExpansion  (stacks_t* stk);
void                stackDecrease   (stacks_t* stk);
bool                is_poizon       (stackElem_t elem);
stackElem_t         stackPop        (stacks_t* stk);
wrongs              stackDestruct   (stacks_t* stk);
wrongs              stackFillPoizon (stacks_t* stk, int start_fill, int end_fill);
wrongs              stackInit       (stacks_t* stk, int capacity ON_DBG(, const char* filename, const char* var_name, int line));
void                printfWrongs    (enum wrongs wrong, stacks_t* stk, FILE* file);
void                stackDump       (stacks_t* stk);
wrongs              stackVerify     (stacks_t* stk);
void                stackUpdateHash (stacks_t* stk);
unsigned long long  calculateHash   (const void* memory, int size_memory);
int                 isZero          (stackElem_t a);
