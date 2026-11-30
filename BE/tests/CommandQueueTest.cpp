#include "core/CommandQueue.h"

#include <gtest/gtest.h>

#include <chrono>
#include <optional>
#include <thread>
#include <vector>

using underlay::core::CommandQueue;
using namespace std::chrono_literals;

TEST(CommandQueue, PopsInPushOrder) {
    CommandQueue<int> queue;
    queue.Push(1);
    queue.Push(2);
    queue.Push(3);
    EXPECT_EQ(queue.WaitPop(0ms).value_or(-1), 1);
    EXPECT_EQ(queue.WaitPop(0ms).value_or(-1), 2);
    EXPECT_EQ(queue.WaitPop(0ms).value_or(-1), 3);
    EXPECT_FALSE(queue.WaitPop(0ms).has_value());
}

TEST(CommandQueue, DrainAllReturnsEverythingInOrderAndEmpties) {
    CommandQueue<int> queue;
    for (int i = 0; i < 5; ++i) {
        queue.Push(i);
    }
    EXPECT_EQ(queue.DrainAll(), (std::vector<int>{0, 1, 2, 3, 4}));
    EXPECT_TRUE(queue.DrainAll().empty());
}

TEST(CommandQueue, WaitPopWakesWhenAnotherThreadPushes) {
    CommandQueue<int> queue;
    std::thread producer([&queue] {
        std::this_thread::sleep_for(50ms);
        queue.Push(42);
    });
    const auto start = std::chrono::steady_clock::now();
    const std::optional<int> item = queue.WaitPop(5s);
    const auto waited = std::chrono::steady_clock::now() - start;
    producer.join();
    EXPECT_EQ(item.value_or(-1), 42);
    EXPECT_LT(waited, 2s);  // 5초를 다 기다리지 않고 넣자마자 깨어났다
}

TEST(CommandQueue, WaitPopTimesOutWhenEmpty) {
    CommandQueue<int> queue;
    const auto start = std::chrono::steady_clock::now();
    EXPECT_FALSE(queue.WaitPop(30ms).has_value());
    EXPECT_GE(std::chrono::steady_clock::now() - start, 25ms);  // 타이머 오차를 조금 봐준다
}

TEST(CommandQueue, CloseWakesWaiterAndRejectsPush) {
    CommandQueue<int> queue;
    std::optional<int> result = 0;
    std::thread waiter([&] { result = queue.WaitPop(5s); });
    std::this_thread::sleep_for(50ms);
    queue.Close();
    waiter.join();  // Close가 깨우지 않으면 5초 걸린다
    EXPECT_FALSE(result.has_value());
    EXPECT_TRUE(queue.IsClosed());
    EXPECT_FALSE(queue.Push(7));
    EXPECT_TRUE(queue.DrainAll().empty());
}

TEST(CommandQueue, FourProducersDeliverEveryItemInPerProducerOrder) {
    constexpr int kProducers = 4;
    constexpr int kPerProducer = 10'000;
    CommandQueue<int> queue;
    std::vector<std::thread> producers;
    for (int p = 0; p < kProducers; ++p) {
        producers.emplace_back([&queue, p] {
            for (int i = 0; i < kPerProducer; ++i) {
                queue.Push(p * kPerProducer + i);
            }
        });
    }
    for (std::thread& producer : producers) {
        producer.join();
    }
    const std::vector<int> items = queue.DrainAll();
    ASSERT_EQ(items.size(), static_cast<size_t>(kProducers * kPerProducer));
    // 생산자 사이 순서는 섞여도 되지만, 한 생산자가 넣은 것끼리는 순서가 지켜져야 한다
    std::vector<int> last(kProducers, -1);
    for (const int item : items) {
        const int producer = item / kPerProducer;
        EXPECT_GT(item, last[producer]);
        last[producer] = item;
    }
}
