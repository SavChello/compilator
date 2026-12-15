#include "compilator.h"


wrongs stackPush(stacks_t* stk, stackElem_t elem) 
{
    ASSERT_OK(stk);
    wrongs wrong = WRONG_ALL_OK;
    if (stk->size + 1 >= stk->capacity)
        wrong = stackExpansion(stk);

    if (wrong == WRONG_ALL_OK) 
    {
        stk->size++;
        stk->info[stk->size - 1] = elem;
    }
    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return wrong;
}   

wrongs stackExpansion(stacks_t* stk) 
{
    ASSERT_OK(stk);
    stackElem_t* temp = (stackElem_t*)realloc(stk->data, (stk->capacity * 2 + 2) * sizeof(stackElem_t));
    if (temp == NULL)
        return WRONG_UNDERFLOW;

    stk->capacity = stk->capacity * 2;
    stk->data = temp;
    stk->info = stk->data + 1;
    stk->info[stk->capacity] = CANARY2;

    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return stackFillPoizon(stk, stk->size, stk->capacity);
}



void stackDecrease(stacks_t* stk) 
{
    ASSERT_OK(stk);
    stackElem_t* temp = (stackElem_t*)realloc(stk->data, (stk->capacity / 2 + 2) * sizeof(stackElem_t));
    if (temp == NULL)
        return ;

    stk->capacity = stk->capacity / 2;
    stk->data = temp;
    stk->info = stk->data + 1;
    stk->info[stk->capacity] = CANARY2;

    stackUpdateHash(stk);
    ASSERT_OK(stk);
}


bool is_poizon(stackElem_t elem) 
{
    if ((isnan(elem) && isnan(POIZON)) || (!isnan(POIZON) && elem == POIZON))
        return true;
    return false;
}

// FIXME: return error code, write popped value via ptr
stackElem_t stackPop(stacks_t* stk) 
{
    ASSERT_OK(stk);
    if (stk->size <= 0)
        return POIZON;

    stackElem_t elem_pops = stk->info[--stk->size];
    stk->info[stk->size] = POIZON;

    stackUpdateHash(stk);
    if (stk->size > 0 && stk->capacity > stk->size * 3)
        stackDecrease(stk);


    ASSERT_OK(stk);
    return elem_pops;
}

wrongs stackDestruct(stacks_t* stk) 
{
    if (stk->data != NULL) 
    {
        for (int i = 0; i < stk->capacity + 2; i++) stk->data[i] = POIZON;
        free(stk->data);
    }

    stk->info = NULL;
    stk->data = NULL;
    stk->capacity = -1;
    stk->size = -1;
    stk->hash_data = 0;
    stk->hash_struct = 0;

    return WRONG_ALL_OK;
}

wrongs stackFillPoizon(stacks_t* stk, int start_fill, int end_fill) 
{
    ASSERT_OK(stk);
    if (end_fill > stk->capacity)
        return WRONG_OVERFLOW;

    for (int i = 0; i < end_fill; i++) 
    {
        if (i < start_fill && is_poizon(stk->info[i]))
            return WRONG_POIZON_BEFORE_END;

        else if (i >= start_fill)
            stk->info[i] = POIZON;
    }
    
    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return WRONG_ALL_OK;
}

wrongs stackInit(stacks_t* stk, int capacity
                 ON_DBG(, const char* filename, const char* var_name, int line)) 
{
    #ifdef STACK_DEBUG
    stk->file = filename;
    stk->name = var_name;
    stk->line = line;
    
    FILE* file = fopen(FILE_TXT, "w");
    if (!file) return WRONG_BAD_TYPE;

    fprintf(file, "Starting logs...\n");
    fclose(file);
    #endif

    if (capacity == 0)
        capacity = 1;
    if (capacity < 0 || stk == NULL)
        return WRONG_BAD_TYPE;

    stk->data = (stackElem_t*) calloc(1, (capacity + 2) * sizeof(stackElem_t));
    if (stk->data == NULL) 
        return WRONG_OVERFLOW;

    stk->data[0] = CANARY1;
    stk->data[capacity + 1] = CANARY2;
    stk->canary_stk1 = CANARY3;
    stk->canary_stk2 = CANARY4;
    stk->info = stk->data + 1;
    stk->capacity = capacity;
    stk->size = 0;

    stackUpdateHash(stk);
    stackFillPoizon(stk, 0, capacity);
    ASSERT_OK (stk);

    return WRONG_ALL_OK;
}

void printfWrongs(enum wrongs wrong, stacks_t* stk, FILE* file) 
{
    const char* wrong_name;
    switch (wrong) 
    {
        case WRONG_ALL_OK:            wrong_name = "false alarm"; break;
        case WRONG_OVERFLOW:          wrong_name = "OVERFLOW"; break;
        case WRONG_UNDERFLOW:         wrong_name = "UNDERFLOW"; break;
        case WRONG_POIZON_BEFORE_END: wrong_name = "break element is data"; break;
        case WRONG_STACK_NULL:        wrong_name = "pointer is null"; break;
        case WRONG_DATA_NULL:         wrong_name = "data is null"; break;
        case WRONG_USE_AFTER_FREE:    wrong_name = "wrong usage after free"; break;
        case WRONG_BAD_TYPE:          wrong_name = "wrong type in program"; break;
        case WRONG_DEAD_CANARY:       wrong_name = "CANARY was dead"; break;
        case WRONG_DEAD_HASH:         wrong_name = "hash was wrong calculated"; break;
    }

    fprintf(file, "stacks_t \"%s\" [%p] created by %s at %d with WRONG [%s]\n", stk->name,
                                                                                (void*)stk,
                                                                                stk->file,
                                                                                stk->line,
                                                                                wrong_name);

}

void stackDump(stacks_t* stk) 
{
    ASSERT_OK(stk);
    printf("stacks_t \"%s\" [%p] created by %s at %d {\n", stk->name,
                                                          (void*)stk,
                                                          stk->file,
                                                          stk->line);
    printf("\tcapacity = %d\n", stk->capacity);
    printf("\tsize = %d\n", stk->size);
    printf("data [%p] {\n", (void*)stk->data);
    printf("\t\tCANARY 1 [0x%llX]\n", (unsigned long long)stk->data[0]);

    for (int i = 0; i < stk->capacity; i++) 
    {
        if (i < stk->size)
            printf("\t\t*[%d] = %lg\n", i, stk->info[i]);
        else
            printf("\t\t [%d] = POIZON\n", i);
    }

    printf("\t\tCANARY 2 [0x%llX]\n", (unsigned long long)stk->info[stk->capacity]);
    printf("\t}\n}\n");
}

wrongs stackVerify(stacks_t* stk) 
{
    FILE* file = fopen(FILE_TXT, "a");

    if (stk == NULL) 
    {
        printfWrongs(WRONG_STACK_NULL, stk, file);
        fclose(file);
        return WRONG_STACK_NULL;
    }

    if (stk->data == NULL) 
    {
        printfWrongs(WRONG_DATA_NULL, stk, file);
        fclose(file);
        return WRONG_DATA_NULL;
    }

    if (stk->size < 0 || stk->capacity < 0 || stk->capacity < stk->size) 
    {
        printfWrongs(WRONG_UNDERFLOW, stk, file);
        fclose(file);
        return WRONG_UNDERFLOW;
    }

    if (!isZero(stk->data[0] - CANARY1) ||
        !isZero(stk->info[stk->capacity] - CANARY2) ||
        !isZero(stk->canary_stk1 - CANARY3) ||
        !isZero(stk->canary_stk2 - CANARY4)) 
    {
        fprintf(file, "dead canaries:\n"
               "IN DATA: [%lf] and [%lf]\n IN STACK: [%lf] and [%lf]\n",
                stk->data[0], stk->info[stk->capacity],
                stk->canary_stk1, stk->canary_stk2);
        printfWrongs(WRONG_DEAD_CANARY, stk, file);
        fclose(file);
        return WRONG_DEAD_CANARY;
    }


    unsigned long long local_hash_data = stk->hash_data;
    unsigned long long local_hash_struct = stk->hash_struct;
    stk->hash_data = 0;
    stk->hash_struct = 0;
    stackUpdateHash(stk);

    if (local_hash_data != stk->hash_data || local_hash_struct != stk->hash_struct) 
    {
        fprintf(file, "dead hash:\n"
               "HASH DATA: [%llu] and [%llu]\nHASH STRUCT: [%llu] and [%llu]\n",
                local_hash_data, stk->hash_data,
                local_hash_struct, stk->hash_struct);
        printfWrongs(WRONG_DEAD_HASH, stk, file);
        fclose(file);
        return WRONG_DEAD_HASH;
    }

    fclose(file);
    return WRONG_ALL_OK;

}

void stackUpdateHash(stacks_t* stk) 
{
    unsigned long long hash_data = 0;
    unsigned long long hash_struct = 0;

    hash_struct ^= calculateHash(&(stk->data), sizeof(stackElem_t*));
    hash_struct ^= calculateHash(&(stk->info), sizeof(stackElem_t*));
    hash_struct ^= calculateHash(&(stk->size), sizeof(int));
    hash_struct ^= calculateHash(&(stk->capacity), sizeof(int));
    hash_struct ^= calculateHash(&(stk->canary_stk1), sizeof(stackElem_t));
    hash_struct ^= calculateHash(&(stk->canary_stk2), sizeof(stackElem_t));

    hash_data   ^= calculateHash(stk->data, (stk->capacity + 2) * sizeof(stackElem_t));

    stk->hash_struct = hash_struct;
    stk->hash_data = hash_data;
}


unsigned long long calculateHash(const void* memory, int size_memory) 
{
    const unsigned char* memory_bytes = (const unsigned char*)memory;
    unsigned long long hash = 5381;

    for (int i = 0; i < size_memory; i++) 
    {
        hash = ((hash << 5) + hash) + memory_bytes[i];
    }
    return hash;
}

int isZero(stackElem_t a) 
{
    return fabs(a) < EPS;
}
