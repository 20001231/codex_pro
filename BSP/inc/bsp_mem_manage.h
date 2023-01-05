#ifndef  __BSP_MEM_MANAGE_H__
#define  __BSP_MEM_MANAGE_H__



void *m_mem_alloc();
void m_mem_free(void *pMem);
void m_mem_pool_init(void);

#endif
