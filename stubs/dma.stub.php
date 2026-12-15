<?php

/** @generate-class-entries */

namespace Chardev {

    /**
     * @var int
     * @cvalue DMA_HEAP_VALID_FD_FLAGS
     */
    const DMA_HEAP_VALID_FD_FLAGS = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_HEAP_VALID_HEAP_FLAGS
     */
    const DMA_HEAP_VALID_HEAP_FLAGS = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_READ
     */
    const DMA_BUF_SYNC_READ = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_WRITE
     */
    const DMA_BUF_SYNC_WRITE = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_RW
     */
    const DMA_BUF_SYNC_RW = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_START
     */
    const DMA_BUF_SYNC_START = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_END
     */
    const DMA_BUF_SYNC_END = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_SYNC_VALID_FLAGS_MASK
     */
    const DMA_BUF_SYNC_VALID_FLAGS_MASK = UNKNOWN;

    /**
     * @var int
     * @cvalue DMA_BUF_NAME_LEN
     */
    const DMA_BUF_NAME_LEN = UNKNOWN;

    /** @not-serializable */
    final class dma_heap_allocation_data
    {
        public int $len = 0;
        public int $fd = 0;
        public int $fd_flags = 0;
        public int $heap_flags = 0;
    }

    /** Allocates $data->len bytes from the heap open at $fd, and sets $data->fd to the buffer's descriptor. */
    function DMA_HEAP_IOCTL_ALLOC(int $fd, dma_heap_allocation_data $data): int {}

    /** $flags is struct dma_buf_sync's one field. */
    function DMA_BUF_IOCTL_SYNC(int $fd, int $flags): int {}
}
