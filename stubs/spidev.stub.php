<?php

/** @generate-class-entries */

namespace Chardev {

    /**
     * @var int
     * @cvalue SPI_CPHA
     */
    const SPI_CPHA = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_CPOL
     */
    const SPI_CPOL = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_MODE_0
     */
    const SPI_MODE_0 = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_MODE_1
     */
    const SPI_MODE_1 = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_MODE_2
     */
    const SPI_MODE_2 = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_MODE_3
     */
    const SPI_MODE_3 = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_MODE_X_MASK
     */
    const SPI_MODE_X_MASK = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_CS_HIGH
     */
    const SPI_CS_HIGH = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_LSB_FIRST
     */
    const SPI_LSB_FIRST = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_3WIRE
     */
    const SPI_3WIRE = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_LOOP
     */
    const SPI_LOOP = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_NO_CS
     */
    const SPI_NO_CS = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_READY
     */
    const SPI_READY = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_TX_DUAL
     */
    const SPI_TX_DUAL = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_TX_QUAD
     */
    const SPI_TX_QUAD = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_RX_DUAL
     */
    const SPI_RX_DUAL = UNKNOWN;

    /**
     * @var int
     * @cvalue SPI_RX_QUAD
     */
    const SPI_RX_QUAD = UNKNOWN;

#ifdef SPI_CS_WORD
    /**
     * @var int
     * @cvalue SPI_CS_WORD
     */
    const SPI_CS_WORD = UNKNOWN;
#endif

#ifdef SPI_TX_OCTAL
    /**
     * @var int
     * @cvalue SPI_TX_OCTAL
     */
    const SPI_TX_OCTAL = UNKNOWN;
#endif

#ifdef SPI_RX_OCTAL
    /**
     * @var int
     * @cvalue SPI_RX_OCTAL
     */
    const SPI_RX_OCTAL = UNKNOWN;
#endif

#ifdef SPI_3WIRE_HIZ
    /**
     * @var int
     * @cvalue SPI_3WIRE_HIZ
     */
    const SPI_3WIRE_HIZ = UNKNOWN;
#endif

#ifdef SPI_RX_CPHA_FLIP
    /**
     * @var int
     * @cvalue SPI_RX_CPHA_FLIP
     */
    const SPI_RX_CPHA_FLIP = UNKNOWN;
#endif

#ifdef SPI_MOSI_IDLE_LOW
    /**
     * @var int
     * @cvalue SPI_MOSI_IDLE_LOW
     */
    const SPI_MOSI_IDLE_LOW = UNKNOWN;
#endif

#ifdef SPI_MOSI_IDLE_HIGH
    /**
     * @var int
     * @cvalue SPI_MOSI_IDLE_HIGH
     */
    const SPI_MOSI_IDLE_HIGH = UNKNOWN;
#endif

#ifdef SPI_MODE_USER_MASK
    /**
     * @var int
     * @cvalue SPI_MODE_USER_MASK
     */
    const SPI_MODE_USER_MASK = UNKNOWN;
#endif

    /**
     * An array of struct spi_ioc_transfer. Addresses given to set() are the caller's: the kernel reads
     * and writes there during SPI_IOC_MESSAGE().
     *
     * @strict-properties
     * @not-serializable
     */
    final class SpiTransfers
    {
        /** @param int $count 0 to 511, the most SPI_IOC_MESSAGE(N) can encode */
        public function __construct(int $count) {}

        /** Writes one whole struct, its fields in order; pad is 0. Buffers bytes() and reads() made for it are freed. */
        public function set(int $index, int $tx_buf, int $rx_buf, int $len, int $speed_hz, int $delay_usecs, int $bits_per_word, int $cs_change, int $tx_nbits, int $rx_nbits, int $word_delay_usecs): void {}

        /** Copies $bytes into a buffer this object owns; sets tx_buf and len. With an rx_buf set, $bytes must be len long. */
        public function bytes(int $index, string $bytes): void {}

        /** Makes a zeroed buffer this object owns; sets rx_buf and len. With a tx_buf set, $length must be len. */
        public function reads(int $index, int $length): void {}

        /** The bytes in the buffer reads() made, or null when there is none. */
        public function received(int $index): ?string {}
    }

    function SPI_IOC_MESSAGE(int $fd, SpiTransfers $transfers): int {}

    /** @param int $value */
    function SPI_IOC_RD_MODE(int $fd, &$value): int {}

    function SPI_IOC_WR_MODE(int $fd, int $value): int {}

    /** @param int $value */
    function SPI_IOC_RD_LSB_FIRST(int $fd, &$value): int {}

    function SPI_IOC_WR_LSB_FIRST(int $fd, int $value): int {}

    /** @param int $value */
    function SPI_IOC_RD_BITS_PER_WORD(int $fd, &$value): int {}

    function SPI_IOC_WR_BITS_PER_WORD(int $fd, int $value): int {}

    /** @param int $value */
    function SPI_IOC_RD_MAX_SPEED_HZ(int $fd, &$value): int {}

    function SPI_IOC_WR_MAX_SPEED_HZ(int $fd, int $value): int {}

    /** @param int $value */
    function SPI_IOC_RD_MODE32(int $fd, &$value): int {}

    function SPI_IOC_WR_MODE32(int $fd, int $value): int {}
}
