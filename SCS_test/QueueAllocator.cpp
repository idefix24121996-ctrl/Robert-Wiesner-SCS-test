#include "QueueAllocator.hpp"
#include "misc.hpp"

QueueAllocator::QueueAllocator()
{
	void* data_pointer = data;

	for (size_t i = 0; i < 64; ++i)
	{
		Q* q_ptr = (Q*)data_pointer;
		q_ptr->end = data_block_size;
		q_ptr->end_block = 0;
		q_ptr->start = data_block_size;
		q_ptr->start_block = 0;
		
		q_ptr += 1;
		data_pointer = (void*)q_ptr;
	}

	for (size_t i = 0; i < bitmap_length; ++i)
	{
		*((unsigned char*)data_pointer + i) = 0;
	}
}

Q* QueueAllocator::create_queue()
{
	Q* output = nullptr;
	for (size_t i = 0; i < 64; ++i)
	{
		output = &q_heads[i];
		if (output->start >=  data_block_size)
		{
			unsigned char block = occupancy->get_empty();
			output->start_block = block;
			output->start = 0;
			output->end_block = block;
			output->end = 0;
			blocks[block].next_block = 0;

			return output;
		}
	}
	on_out_of_memory();
	return nullptr;
}

void QueueAllocator::destroy_queue(Q* q)
{
	// check nullptr
	if (q == nullptr)
	{
		on_illegal_operation();
		return;
	}

	// check uninitialized queue
	if (q->start >= data_block_size)
	{
		on_illegal_operation();
		return;
	}

	unsigned char block_index = q->start_block;

	while (block_index != q->end_block)
	{
		Block* block = &blocks[block_index];
		unsigned char new_index = block->next_block;
		occupancy->empty(block_index);
		block_index = new_index;
	}
	occupancy->empty(block_index);
	
	q->start = data_block_size;
	q->start_block = data_block_size;
	q->end = data_block_size;
	q->end_block = data_block_size;
}

void QueueAllocator::enqueue_byte(Q* q, unsigned char b)
{
	// check nullptr
	if (q == nullptr)
	{
		on_illegal_operation();
		return;
	}

	// check uninitialized queue
	if (q->start >= data_block_size)
	{
		on_illegal_operation();
		return;
	}

	Block* end_block = &blocks[q->end_block];
	// only enqueue if there is enough memory
	Block* prev_end_block = end_block;
	unsigned char prev_end = q->end;
	

	if (q->end >= 6)
	{
		unsigned char new_end_index = occupancy->get_empty();

		if (new_end_index == 255)
		{
			on_out_of_memory();
			return;
		}

		end_block->next_block = new_end_index;
		q->end_block = new_end_index;
		q->end = 0;
	}
	else
		q->end += 1;

	prev_end_block->bytes[prev_end] = b;
}

unsigned char QueueAllocator::dequeue_byte(Q* q)
{
	// check nullptr
	if (q == nullptr)
	{
		on_illegal_operation();
		return 0;
	}

	// check uninitialized queue
	if (q->start >= data_block_size)
	{
		on_illegal_operation();
		return 0;
	}

	Block* start_block = &blocks[q->start_block];

	unsigned char output = start_block->bytes[q->start];

	q->start += 1;

	if (q->start >= 6)
	{
		if (q->start_block != q->end_block)
		{
			// remove the start block from the queue
			unsigned char new_start_index = start_block->next_block;
			occupancy->empty(q->start_block);
			q->start_block = new_start_index;
			q->start = 0;
		}
		else
		{
			q->end = 0;
			q->start = 0;
		}
	}
	return output;
}

void QueueAllocator::OccupancyBitmap::empty(unsigned char what)
{
	unsigned char byte = what / 8;
	unsigned char bit = what % 8;

	if (!((bitmap[byte] << 7 - bit) >> 7))
	{
		on_illegal_operation();
		return;
	}

	bitmap[byte] &= ~(1 << bit);
}

unsigned char QueueAllocator::OccupancyBitmap::get_empty()
{
	unsigned char byte;
	unsigned char bit;

	for (byte = 0; byte < 28; ++byte)
	{
		// if there is some space find it
		if (bitmap[byte] != 255)
		{
			bool bit_value;
			for (bit = 0; bit < 8; ++bit)
			{
				bit_value = (bitmap[byte] << 7 - bit) >> 7;
				if (!bit_value)
				{
					break;
				}
			}
			if (!bit_value)
				break;
		}
	}

	// in last byte only first 4 bits matter
	if (byte >= 27 && bit >= 3)
	{
		on_out_of_memory();
		return 255;
	}

	bitmap[byte] |= 1 << bit;
	return byte * 8 + bit;
}