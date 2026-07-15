#include <iostream>
#include "QueueAllocator.hpp"
#include <vector>
int main()
{
    
    // tests
    std::unique_ptr<QueueAllocator> test_allocator = std::make_unique<QueueAllocator>();

    Q* q0 = test_allocator->create_queue();
    test_allocator->enqueue_byte(q0, 0);
    test_allocator->enqueue_byte(q0, 1);
    Q* q1 = test_allocator->create_queue();
    test_allocator->enqueue_byte(q1, 3);
    test_allocator->enqueue_byte(q0, 2);
    test_allocator->enqueue_byte(q1, 4);
    printf("%d", test_allocator->dequeue_byte(q0));
    printf("%d\n", test_allocator->dequeue_byte(q0));
    test_allocator->enqueue_byte(q0, 5);
    test_allocator->enqueue_byte(q1, 6);
    printf("%d", test_allocator->dequeue_byte(q0));
    printf("%d\n", test_allocator->dequeue_byte(q0));
    test_allocator->destroy_queue(q0);
    printf("%d", test_allocator->dequeue_byte(q1));
    printf("%d", test_allocator->dequeue_byte(q1));
    printf("%d\n", test_allocator->dequeue_byte(q1));
    test_allocator->destroy_queue(q1);

    Q* q3 = test_allocator->create_queue();
    for (std::size_t i = 0; i < 1790; ++i)
    {
        std::cout << i << " ";
        test_allocator->enqueue_byte(q3, 1);
        
    }
    test_allocator->destroy_queue(q3);
    
    q3 = test_allocator->create_queue();
    for (std::size_t i = 0; i < 1790; ++i)
    {
        std::cout << i << " ";
        test_allocator->enqueue_byte(q3, 1);

    }
    test_allocator->destroy_queue(q3);

    std::vector<Q*> q_filler{};
    // 65 to test failure as well
    for (size_t i = 0; i < 65; ++i)
    {
        std::cout << i << " ";
        q_filler.push_back(test_allocator->create_queue());
    }
    for (size_t i = 0; i < 65; ++i)
    {
        std::cout << i << " ";
        test_allocator->destroy_queue(q_filler[i]);
    }
}
