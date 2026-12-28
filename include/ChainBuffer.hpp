#pragma once

#include <algorithm>
#include <stdint.h>
#include <cstring>
#include <unistd.h>

/**
 * @brief ChainBuffer is linked list of memory blocks.
 * 
 */
class ChainBuffer {
public:
    ChainBuffer() {
        allocateNextChain();
    }

    /**
     * @brief Reads data from front of the buffer.
     *
     * @param dst Destination buffer to store read data.
     * @param size Size of destination buffer.
     * @return std::size_t Number of bytes read.
     */
    std::size_t read_front(void* dst, std::size_t size) {
        size = std::min(size, this->size_);
        uint8_t* dst_ = (uint8_t*)dst;

        std::size_t bytesRead{};
        while (bytesRead < size) {
            std::size_t toRead = size - bytesRead;

            Chunk* chunk = head;

            std::size_t canRead = std::min(toRead, chunk->write - chunk->read);
            if (dst_ != nullptr) memcpy(dst_ + bytesRead, chunk->data + chunk->read, canRead);

            bytesRead += canRead;
            chunk->read += canRead;
            size_ -= canRead;

            if (chunk->read == chunk->size) {
                Chunk* temp = head;
                head = head->next;
                deallocateChain(temp);
            }
        }
        if (head == nullptr) {
            tail = head;
            currFactor = 1;
        }
        return bytesRead;
    }

    /**
     * @brief Erases bytes of @p size from front of the buffer.
     *
     * @param size Number of bytes to be erased.
     */
    void erase_front(std::size_t size) {
        read_front(nullptr, size);
    }

    /**
     * @brief Reads data from front of the buffer without modifiying.
     *
     * @param dst Destination buffer to store read data.
     * @param size Number of bytes read.
     * @return std::size_t Number of bytes read.
     */
    std::size_t peek_front(void* dst, std::size_t size) {
        uint8_t* dst_ = (uint8_t*)dst;
        std::size_t bytesRead{};

        Chunk* chunk = head;

        while (bytesRead < size) {
            std::size_t toRead = size - bytesRead;

            std::size_t canRead = std::min(toRead, chunk->write - chunk->read);
            memcpy(dst_ + bytesRead, chunk->data + chunk->read, canRead);

            bytesRead += canRead;

            chunk = chunk->next;
        }

        return bytesRead;
    }

    /**
     * @brief Writes data to back of the buffer.
     *
     * @param src Source buffer to read data from.
     * @param size Number of bytes write.
     */
    void write_back(void* src, std::size_t size) {
        uint8_t* src_ = (uint8_t*)src;

        std::size_t bytesWrite{};
        while (bytesWrite < size) {
            std::size_t toWrite = size - bytesWrite;

            if (tail == nullptr) allocateNextChain();
            Chunk* chunk = tail;

            std::size_t canWrite = std::min(toWrite, chunk->size - chunk->write);
            memcpy(chunk->data + chunk->write, src_ + bytesWrite, canWrite);

            bytesWrite += canWrite;
            chunk->write += canWrite;
            size_ += canWrite;

            if (chunk->write == chunk->size) {
                allocateNextChain();
            }
        }
    }

    /**
     * @brief Returns the size of readable data.
     *
     * @return std::size_t
     */
    std::size_t size() { return size_; };
private:
    struct Chunk {
        uint8_t* data;
        std::size_t size;
        std::size_t read, write;
        Chunk* next;
    };
    Chunk* head{};
    Chunk* tail{};

    const std::size_t minSize = 4 * 1024;
    const int maxFactor = 16;
    int currFactor = 1;
    std::size_t size_{};

    std::size_t nextChainSize() {
        int factor = currFactor;
        currFactor = std::min(maxFactor, currFactor + 1);
        return minSize * factor;
    }

    void allocateNextChain() {
        std::size_t size = nextChainSize();

        uint8_t* data = (uint8_t*)malloc(size);

        Chunk* chunk = (Chunk*)malloc(sizeof(Chunk));
        chunk->data = data;
        chunk->size = size;
        chunk->read = 0;
        chunk->write = 0;
        chunk->next = nullptr;

        if (!head) {
            head = chunk;
            tail = head;
            return;
        }

        tail->next = chunk;
        tail = chunk;
        return;
    }
    void deallocateChain(Chunk* chank) {
        free(chank->data);
        free(chank);
    }
};