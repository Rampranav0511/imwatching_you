#include<stdio.h>

struct header{
	uint8_t slotsinuse;
	uint8_t freespace_start;
	uint8_t freespace_end;
};

struct slot{
	uint16_t offset;
	uint16_t length;
};

uint8_t buf[4096];//test page kinda
//for later : uint8_t record_maker(const void *name,const void *item,uint8_t quantity){ // this function returns the length of the record
 

void init_page(uint8_t *buf){
	struct header *p=buf;
	p->slotsinuse=0;
	p->freespace_start=sizeof(struct header);
	p->freespace_end=4096; }

int insert(const void *record,uint8_t *buf,uint16_t length){
	struct header *q=buf;
	struct slot *s=buf+q->freespace_start;//freespace_start is better than sizeof header as the location keeps updating
 //uint8_t avlb=q->freespace_end-q->freespace_start; nope , wraparound issues
	
       	/*as of now we just kept it as boundary case, 
	 * indicating that a new page has to be created to accomodate the record*/
	if(q->freespace_end-q->freespace_start<length+sizeof(struct slot)) return -1;

	s->offset=q->freespace_end-length;
	s->length=length;
	//add the record and the slot pointing to its address in the test buffer

	memcpy(buf+q->freespace_end-length,record,length);
	q->slotsinsuse++;
	q->freespace_start+=sizeof(struct slot);
	q->freespace_end-=length;
}
/* for now, we will just mark the slot of the record to be deleted as empty, and later we will compact the record(unused)
 * allocate for the new record if there is a shortage of space, so insert function has to check for this asw*/
int deletee(uint8_t *buf,int slot_no){
	struct header *q=buf; // simply , a def line
	struct slot *s=buf+sizeof(struct header);
	if(slot_no>=q->slotsinuse) return -1; //there is no such slot holding a record's length and offset
	//check for the already deleted case now
	if(s[slot_no].offset==0) return -1 //this
		
	s[slot_no].offset=0;//deletion part
	s[slot_no].length=0;
	return 1; //success
}
//update is basically delete+insert type

	

	
