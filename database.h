struct header{
	uint8_t slotsinuse;
	uint8_t freespace_start;
	uint8_t freespace_end;
};
struct slot{
	uint16_t offset;
	uint16_t length;
};
int writepage(int fd,uint8_t *buf,uint32_t page_no);
uint32_t page_count(int fd);
int pageread(int fd,uint8_t *buf,uint32_t page_no);
int allocate(int fd);
const void *record_maker(uint8_t *randombuf,const void *pkey,const void *value , uint16_t pkeylen,uint16_t valuelen);
void init_page(uint8_t *buf);
int insert(const void *record,uint8_t *buf,uint16_t length);
int deletee(uint8_t *buf,int slot_no);
int compaction(uint8_t *buf);
int update(uint8_t *buf,const void *newrec,uint16_t slot_no,uint16_t len_new);

