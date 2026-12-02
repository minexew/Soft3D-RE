#include "soft3d/Renderable.hpp"

#include "soft3d/s3dBaseMath.hpp"

namespace soft3d {
namespace {

int CompareForward(const void* leftPointer, const void* rightPointer)
{
    const auto* left = static_cast<Renderable* const*>(leftPointer);
    const auto* right = static_cast<Renderable* const*>(rightPointer);
    if ((*left)->sortKey < (*right)->sortKey) {
        return 1;
    }
    if ((*left)->sortKey > (*right)->sortKey) {
        return -1;
    }
    return 0;
}

int CompareReverse(const void* leftPointer, const void* rightPointer)
{
    const auto* left = static_cast<Renderable* const*>(leftPointer);
    const auto* right = static_cast<Renderable* const*>(rightPointer);
    if ((*left)->sortKey > (*right)->sortKey) {
        return 1;
    }
    if ((*left)->sortKey < (*right)->sortKey) {
        return -1;
    }
    return 0;
}

} // namespace

void RenderQueues::Clear()
{
    for (Queue& queue : queues) {
        queue.count = 0;
    }
}

bool RenderQueues::Submit(Renderable* renderable, std::size_t queueIndex)
{
    if (queueIndex >= queueCount) {
        return false;
    }
    Queue& queue = queues[queueIndex];
    if (queue.count >= queueCapacity) {
        return false;
    }
    queue.entries[queue.count++] = renderable;
    return true;
}

void RenderQueues::SortSceneQueues(bool reverse)
{
    static constexpr std::size_t sortedQueues[] = {0, 1, 3, 4, 5, 6};
    for (std::size_t index : sortedQueues) {
        Queue& queue = queues[index];
        if (queue.count > 1) {
            QsortPointerArray(queue.entries.data(), static_cast<int32_t>(queue.count),
                              reverse ? CompareReverse : CompareForward);
        }
    }
}

void RenderQueues::RenderSceneQueues()
{
    for (std::size_t index = 0; index < sceneQueueCount; ++index) {
        Queue& queue = queues[index];
        for (std::size_t entry = 0; entry < queue.count; ++entry) {
            queue.entries[entry]->Render();
        }
    }
}

void RenderQueues::RenderOverlayQueue()
{
    Queue& queue = queues[sceneQueueCount];
    for (std::size_t entry = 0; entry < queue.count; ++entry) {
        queue.entries[entry]->Render();
    }
}

std::size_t RenderQueues::GetCount(std::size_t queueIndex) const
{
    return queueIndex < queueCount ? queues[queueIndex].count : 0;
}

} // namespace soft3d
