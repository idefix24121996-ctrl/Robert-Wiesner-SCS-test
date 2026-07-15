#pragma once 
#include<iostream>

// trying operations on empty queue
void on_illegal_operation()
{
	std::cout << "illegal operation" << std::endl;
}
// run out of memory
void on_out_of_memory()
{
	std::cout << "out of memory" << std::endl;
}