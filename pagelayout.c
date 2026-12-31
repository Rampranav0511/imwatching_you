#include<stdio.h>
struct header{
	uint16_t slotsinuse;
	uint16_t freespace_start;
	uint16_t freespace_end;
};

struct slot{
	uint16_t offset;
	uint16_t length;
};

uint8_t buf[4096];//test page kinda
//for later :
 const void *record_maker(uint8_t *randombuf,const void *pkey,const void *value,uint16_t pkeylen,uint16_t valuelen){
	 memcpy(randombuf,&pkeylen,2);
	 memcpy(randombuf+2,&valuelen,2);
	 memcpy(randombuf+4,pkey,pkeylen);
	 memcpy(randombuf+4+pkeylen,value,valuelen);

	 return 4+pkeylen+valuelen;
 }	
                                                                                                                                   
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

//compaction part
int compaction(uint8_t *buf){
	uint8_t freeend=4096;
	struct header *q=buf;
	struct slot *s;
	uint8_t backupbuf[4096];
	memcpy(backupbuf,buf,4096);//this is from where we ignore the holes while writing to buffer
	for(int i=0;i<q->slotsinuse;i++){
		 if(slot[i].length==0)
			 continue;
		 freeend-=s[i].length;//this serves two purposes , one being freeend adjust and lets us write at the perfect index
		 memcpy(buf+freend,backupbuf+s[i].offset,s[i].length);//basically memcpy overwrites stuff asw
		 s[i].offset=freend;
	}
	q->freespace_end=freend;//this was like a tracker so finally it adjusts to the freespace anyways
	return 1;//success
}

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
		if(h->freespace_end-h->freespace_start<len_new){
			int l=0;
			for(int i=0;i<h->slotsinuse;i++){//whole thing is to check whether it will fit or not even after compacting
				if(i!=slot_no)//counts every record except the one being updated ,checking for space
					l+=s[i].length;
			}
			if(len_new>4096-h->freespace_start-l)//l is basically the space occupied by the records except the one to be updated
				return -1;//failure
		s[slot_no].length=0;//this is natural cuz if the record doesnt fit, delete the old one and then compact to find space for the new(updated)	
		compaction(buf);
			}


		memcpy(buf+h->freespace_end-len_new,newrec,len_new);
		s[slot_no].offset=h->freespace_end-len_new;
		s[slot_no].length=len_new;
		h->freespace_end-=len_new;
		return 1;//success
		}



	
		

}
	
