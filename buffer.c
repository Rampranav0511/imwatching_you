#include<stdio.h>
#include"database.h"

int size=10;
//buffer pool has the following functions
//first - check for a page in it and return that particular page number or reecord (usually identified by pkey at the start of the record)
//cuz a page can be an internal page or a leaf page
//if not present, read it from the file into in memory and simultaneously write it into the buffer
//if the buffer is full , evict a page (prolly lru ) and then write the newly read page
//how would we know if a buffer is full , on every insert we keep updating the free space list and check with that
int bufsize=4096*size;

uint8_t pool[bufsize];
//we have to identify whether a frame is present or not in the buffer
/* but ideally , the array alone cannot be a buffer, because a buffer pool also keeps in track of dirty pages
 *  (the ones which have been updated in-memory but the changes arent written to the disk)*/
// a good practice is to identify if a page is dirty ,write that to disk first and later perform stuff we wanted to do 
// so a struct for a frame is a better choice,which contains the valid/invalid(dirty) bit,the page and page_no

struct frame{
	uint32_t page_no;
	int valid,dirty;
	uint8_t b[4096];//this is each page
};
struct frame pool[bufsize];//this is an array of structs (our whole buffer pool basically)
/*fxns for my ref , perform op(insert,update,delete,whatever) , check for in memory pool for the page , if not there , pull it from disk ,
 *  at the same time update the buffer pool
 *  2nd , keep track of the frames in the buffer pool
 *  check before it fills
 *  once it fills ,find a victim page(last recently used)
 *  ok the starting conditions for these are : lets say we are trying to update page 5 ,
 *  we check whether the page to be made changes on is in memory(in the pool or nah),if its there fine ,ie page 5 is in pool
 *  lets say if its not there, and at the same time , the buffer pool is full,then we need to read the page from the disk and update the pool
 *  but the pool now is full , so find a victim page,replace that with the newly read page */
//okay ,prologue ,any operation(insert,update,delete) after its done, that page is written to the buffer pool
int update_to_buffer(struct frame pool,uint8_t *buf){
	struct frame *p;
	//p->page_no= hmmm gotta see this later
	memcpy(p->b,buf,4096);
	p->dirty=1;
};








