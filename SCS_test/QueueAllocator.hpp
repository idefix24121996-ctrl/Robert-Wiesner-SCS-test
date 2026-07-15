#pragma once

struct Q
{
	// these are basically pointers into blocks with size_t = unsigned char
	unsigned char start_block = 0, start = 0, end_block = 0, end = 0;
};

class QueueAllocator
{
public: 
	Q* create_queue();
	void destroy_queue(Q* q);
	void enqueue_byte(Q* q, unsigned char b);
	unsigned char dequeue_byte(Q* q);

	QueueAllocator();

private:
	unsigned char data[2048];

	// 8 bit blocks means we can have 265 blocks, so my "pointers" are one byte
	unsigned char data_block_size = 8;

	Q* q_heads = (Q*)data;

	// each head takes 4 bytes and there are going to be up to 64 of them
	const size_t q_heads_length = 256;

	struct OccupancyBitmap
	{
	private:
		// bit of napkin math shows that: sizeof(heads) == 32blocks so there are 224 blocks aka 1792 bytes remaining
		// #blocks * 8 + bits(bitmap) == 1792 and bits(bitmap) = #blocks / 8 
		// 
		// after some rounding #blocks = 220 and sizeof(bitmap) = 28		
		unsigned char bitmap[28];

	public:
		// returns index of the first free block and books it
		unsigned char get_empty();
		// unbooks the block with the given index
		void empty(unsigned char what);
	};

	const size_t bitmap_length = 28;

	struct Block
	{
		unsigned char bytes[7];
		unsigned char next_block = 0;
	};

	OccupancyBitmap* occupancy = (OccupancyBitmap*)(data + q_heads_length);
	Block* blocks = (Block*)(((unsigned char*)occupancy) + bitmap_length);

};
// 1592 + 199 
// 
