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
	q->slotsinuse++;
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
// for updating records,we can consider two cases, one where the updated record is exactly the size of the prev record or lesser in size
// second being where the updated record is bigger than the initial record, this case, a free slot has to be used and now the slots points to this address


int update(uint8_t *buf,const void *newrec,uint16_t slot_no,uint16_t len_new){/* yyou dont really need the old record data,so passing the slotno works since it already holds the initial record info*/

	struct header *q=buf;
	struct slot *s=buf+sizeof(header);

	if(slot_no>=h->slotsinuse || s[slot_no].length == 0 || len_new == 0)
		return -1;
	if(len_new<=s[slot_no].length){//first case
		memcpy(buf+s[slot_no].offset,newrec,len_new);
		s[slot].length=len_new;//offset remains same obv
		}
	if(len_new>s[slot_no].length){//now we need to add this as a new record
		if(h->freespace_end-h>freespace_start>=len_new){
			memcpy(buf+h->freespace_end-len_new,newrec,len_new);
			s[slot_no].offset=freespace_end-len_new;
			s[slot_no].length=len_new;
		}
		else{
			//we need to perform page compaction and then do the insert
		}



	
		

}
	
