#include "bsp_mem_manage.h"
#include "includes.h"
/*
*********************************************************************************************************
*	                                        ¶¯Ì¬ÄÚ´æ·ÖÅä
*********************************************************************************************************
*/
#define MEMPOOL_BLOCK_SIZE  128
#define MEMPOOL_OBJECTS (2048/MEMPOOL_BLOCK_SIZE)                      // number of Memory Pool Objects
 
osMemoryPoolAttr_t mpid_MemPool_attr =
{
  .name = "mem pool"
};

static osMemoryPoolId_t mpid_MemPool;                  // memory pool id
  

void m_mem_pool_init(void)
{
  mpid_MemPool = osMemoryPoolNew(MEMPOOL_OBJECTS, MEMPOOL_BLOCK_SIZE, &mpid_MemPool_attr);
}

void* m_mem_alloc()
{
  return osMemoryPoolAlloc(mpid_MemPool, 0U);  
}

void m_mem_free(void *pMem)
{
  osMemoryPoolFree(mpid_MemPool, pMem);  
}

