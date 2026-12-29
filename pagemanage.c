#include<stdio.h>
#include"pagelayout.c"
// page manager with basic read,write,fresh alloc fxns
struct header{
	uint8_t slotsinuse;
	uint8_t freespace_start;
	uint8_t freespace_end;
};
struct slot{
	uint16_t offset;
	uint16_t length;
};
uint8_t buf[4096];
uint32_t page_count(int fd){//reads the file header for checking the number of pages present in the file
	uint32_t count=0;
	if(pread(fd,&count,sizeof(count),0)<0)
		perror("read count");

	return count;
int writepage(int fd,uint8_t *buf,uint32_t page_no){//pwrite and pread return the number of bytes transferred
	int k=pwrite(fd,buf,4096,(page_no+1)*4096);//page_no+1, cuz first page is reserved for file header
        if(k==4096)
	       	return 1;//successs
	else
		return -1;
}
int pageread(int fd,uint8_t *buf,uint32_t page_no){
	int l=pread(fd,buf,4096,(page_no+1)*4096);//last arg is the starting byte pos of read/write in pread and pwrite
	if(l==4096)
		return 1;//successs
	else
		return -1;
int allocate(int fd){
	uint32_t page_no = page_count(fd);
	uint8_t buf[4096];
	init_page(buf);

	if(writepage(fd,buf,page_no)<0)
		return -1;
	uint32_t count=page_no +1;
	if(pwrite(fd,&count,sizeof(count),0)!=sizeof(count));// changes the page count in the file header
		return -1;
	return page_no;
}
