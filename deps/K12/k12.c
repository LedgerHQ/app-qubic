/**
 * Code in this file is migrated from the Qubic repository (https://github.com/qubic/qubic-cli/blob/main/K12AndKeyUtil.h)
*/

#include "k12.h"
#include <string.h>   // memset, explicit_bzero

/* Alignment-safe 64-bit load: casting a uint8_t* to unsigned long long* is
 * undefined behaviour unless the pointer is 8-byte aligned, and on Cortex-M
 * the compiler lowers it to LDRD, which faults on unaligned addresses. */
static unsigned long long load64(const uint8_t *p) {
    unsigned long long v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static void keccak_p1600_permute_12rounds(uint8_t *state) {
    declareABCDE
    unsigned long long *stateAsLanes = (unsigned long long *) state;
    copyFromState(stateAsLanes)
    rounds12
    copyToState(stateAsLanes)
}

static void kangaroo_twelve_f_absorb(KangarooTwelve_F *instance, const uint8_t *data, unsigned long long dataByteLen) {
    unsigned long long i = 0;
    while (i < dataByteLen) {
        if (!instance->byteIOIndex && dataByteLen >= i + K12_rateInBytes) {
            declareABCDE
            unsigned long long *stateAsLanes = (unsigned long long *) instance->state;
            copyFromState(stateAsLanes)
            unsigned long long modifiedDataByteLen = dataByteLen - i;
            while (modifiedDataByteLen >= K12_rateInBytes) {
                Aba ^= load64(data + 0 * 8);
                Abe ^= load64(data + 1 * 8);
                Abi ^= load64(data + 2 * 8);
                Abo ^= load64(data + 3 * 8);
                Abu ^= load64(data + 4 * 8);
                Aga ^= load64(data + 5 * 8);
                Age ^= load64(data + 6 * 8);
                Agi ^= load64(data + 7 * 8);
                Ago ^= load64(data + 8 * 8);
                Agu ^= load64(data + 9 * 8);
                Aka ^= load64(data + 10 * 8);
                Ake ^= load64(data + 11 * 8);
                Aki ^= load64(data + 12 * 8);
                Ako ^= load64(data + 13 * 8);
                Aku ^= load64(data + 14 * 8);
                Ama ^= load64(data + 15 * 8);
                Ame ^= load64(data + 16 * 8);
                Ami ^= load64(data + 17 * 8);
                Amo ^= load64(data + 18 * 8);
                Amu ^= load64(data + 19 * 8);
                Asa ^= load64(data + 20 * 8);
                rounds12
                data += K12_rateInBytes;
                modifiedDataByteLen -= K12_rateInBytes;
            }
            copyToState(stateAsLanes)
            i = dataByteLen - modifiedDataByteLen;
        } else {
            uint8_t partialBlock;
            if ((dataByteLen - i) + instance->byteIOIndex > K12_rateInBytes) {
                partialBlock = K12_rateInBytes - instance->byteIOIndex;
            } else {
                partialBlock = (uint8_t) (dataByteLen - i);
            }
            i += partialBlock;

            if (!instance->byteIOIndex) {
                unsigned int j = 0;
                for (; (j + 8) <= (unsigned int) (partialBlock >> 3); j += 8) {
                    ((unsigned long long *) instance->state)[j + 0] ^= load64(data + (j + 0) * 8);
                    ((unsigned long long *) instance->state)[j + 1] ^= load64(data + (j + 1) * 8);
                    ((unsigned long long *) instance->state)[j + 2] ^= load64(data + (j + 2) * 8);
                    ((unsigned long long *) instance->state)[j + 3] ^= load64(data + (j + 3) * 8);
                    ((unsigned long long *) instance->state)[j + 4] ^= load64(data + (j + 4) * 8);
                    ((unsigned long long *) instance->state)[j + 5] ^= load64(data + (j + 5) * 8);
                    ((unsigned long long *) instance->state)[j + 6] ^= load64(data + (j + 6) * 8);
                    ((unsigned long long *) instance->state)[j + 7] ^= load64(data + (j + 7) * 8);
                }
                for (; (j + 4) <= (unsigned int) (partialBlock >> 3); j += 4) {
                    ((unsigned long long *) instance->state)[j + 0] ^= load64(data + (j + 0) * 8);
                    ((unsigned long long *) instance->state)[j + 1] ^= load64(data + (j + 1) * 8);
                    ((unsigned long long *) instance->state)[j + 2] ^= load64(data + (j + 2) * 8);
                    ((unsigned long long *) instance->state)[j + 3] ^= load64(data + (j + 3) * 8);
                }
                for (; (j + 2) <= (unsigned int) (partialBlock >> 3); j += 2) {
                    ((unsigned long long *) instance->state)[j + 0] ^= load64(data + (j + 0) * 8);
                    ((unsigned long long *) instance->state)[j + 1] ^= load64(data + (j + 1) * 8);
                }
                if (j < (unsigned int) (partialBlock >> 3)) {
                    ((unsigned long long *) instance->state)[j + 0] ^= load64(data + (j + 0) * 8);
                }
                if (partialBlock & 7) {
                    unsigned long long lane = 0;
                    memcpy(&lane, data + (partialBlock & 0xFFFFFFF8), partialBlock & 7);
                    ((unsigned long long *) instance->state)[partialBlock >> 3] ^= lane;
                }
            } else {
                unsigned int _sizeLeft = partialBlock;
                unsigned int _lanePosition = instance->byteIOIndex >> 3;
                unsigned int _offsetInLane = instance->byteIOIndex & 7;
                const uint8_t *_curData = data;
                while (_sizeLeft > 0) {
                    unsigned int _bytesInLane = 8 - _offsetInLane;
                    if (_bytesInLane > _sizeLeft) {
                        _bytesInLane = _sizeLeft;
                    }
                    if (_bytesInLane) {
                        unsigned long long lane = 0;
                        memcpy(&lane, (void *) _curData, _bytesInLane);
                        ((unsigned long long *) instance->state)[_lanePosition] ^= (lane << (_offsetInLane << 3));
                    }
                    _sizeLeft -= _bytesInLane;
                    _lanePosition++;
                    _offsetInLane = 0;
                    _curData += _bytesInLane;
                }
            }

            data += partialBlock;
            instance->byteIOIndex += partialBlock;
            if (instance->byteIOIndex == K12_rateInBytes) {
                keccak_p1600_permute_12rounds(instance->state);
                instance->byteIOIndex = 0;
            }
        }
    }
}

void kangaroo_twelve(const uint8_t *input, unsigned int inputByteLen, uint8_t *output, unsigned int outputByteLen) {
    KangarooTwelve_F queueNode;
    KangarooTwelve_F finalNode;
    unsigned int blockNumber, queueAbsorbedLen;

    memset(&finalNode, 0, sizeof(KangarooTwelve_F));
    const unsigned int len = inputByteLen ^ ((K12_chunkSize ^ inputByteLen) & -(K12_chunkSize < inputByteLen));
    kangaroo_twelve_f_absorb(&finalNode, input, len);
    input += len;
    inputByteLen -= len;
    if (len == K12_chunkSize && inputByteLen) {
        blockNumber = 1;
        queueAbsorbedLen = 0;
        finalNode.state[finalNode.byteIOIndex] ^= 0x03;
        if (++finalNode.byteIOIndex == K12_rateInBytes) {
            keccak_p1600_permute_12rounds(finalNode.state);
            finalNode.byteIOIndex = 0;
        } else {
            finalNode.byteIOIndex = (finalNode.byteIOIndex + 7) & ~7;
        }

        while (inputByteLen > 0) {
            const unsigned int chunk_len = K12_chunkSize ^ ((inputByteLen ^ K12_chunkSize) & -(inputByteLen < K12_chunkSize));
            memset(&queueNode, 0, sizeof(KangarooTwelve_F));
            kangaroo_twelve_f_absorb(&queueNode, input, chunk_len);
            input += chunk_len;
            inputByteLen -= chunk_len;
            if (chunk_len == K12_chunkSize) {
                ++blockNumber;
                queueNode.state[queueNode.byteIOIndex] ^= K12_suffixLeaf;
                queueNode.state[K12_rateInBytes - 1] ^= 0x80;
                keccak_p1600_permute_12rounds(queueNode.state);
                queueNode.byteIOIndex = K12_capacityInBytes;
                kangaroo_twelve_f_absorb(&finalNode, queueNode.state, K12_capacityInBytes);
            } else {
                queueAbsorbedLen = chunk_len;
            }
        }

        if (queueAbsorbedLen) {
            if (++queueNode.byteIOIndex == K12_rateInBytes) {
                keccak_p1600_permute_12rounds(queueNode.state);
                queueNode.byteIOIndex = 0;
            }
            if (++queueAbsorbedLen == K12_chunkSize) {
                ++blockNumber;
                queueAbsorbedLen = 0;
                queueNode.state[queueNode.byteIOIndex] ^= K12_suffixLeaf;
                queueNode.state[K12_rateInBytes - 1] ^= 0x80;
                keccak_p1600_permute_12rounds(queueNode.state);
                queueNode.byteIOIndex = K12_capacityInBytes;
                kangaroo_twelve_f_absorb(&finalNode, queueNode.state, K12_capacityInBytes);
            }
        } else {
            memset(queueNode.state, 0, sizeof(queueNode.state));
            queueNode.byteIOIndex = 1;
            queueAbsorbedLen = 1;
        }
    } else {
        if (len == K12_chunkSize) {
            blockNumber = 1;
            finalNode.state[finalNode.byteIOIndex] ^= 0x03;
            if (++finalNode.byteIOIndex == K12_rateInBytes) {
                keccak_p1600_permute_12rounds(finalNode.state);
                finalNode.byteIOIndex = 0;
            } else {
                finalNode.byteIOIndex = (finalNode.byteIOIndex + 7) & ~7;
            }

            memset(queueNode.state, 0, sizeof(queueNode.state));
            queueNode.byteIOIndex = 1;
            queueAbsorbedLen = 1;
        } else {
            blockNumber = 0;
            if (++finalNode.byteIOIndex == K12_rateInBytes) {
                keccak_p1600_permute_12rounds(finalNode.state);
                finalNode.state[0] ^= 0x07;
            } else {
                finalNode.state[finalNode.byteIOIndex] ^= 0x07;
            }
        }
    }

    if (blockNumber) {
        if (queueAbsorbedLen) {
            blockNumber++;
            queueNode.state[queueNode.byteIOIndex] ^= K12_suffixLeaf;
            queueNode.state[K12_rateInBytes - 1] ^= 0x80;
            keccak_p1600_permute_12rounds(queueNode.state);
            kangaroo_twelve_f_absorb(&finalNode, queueNode.state, K12_capacityInBytes);
        }
        unsigned int n = 0;
        for (unsigned long long v = --blockNumber; v && (n < sizeof(unsigned long long)); ++n, v >>= 8) {
        }
        uint8_t encbuf[sizeof(unsigned long long) + 1 + 2];
        for (unsigned int i = 1; i <= n; ++i) {
            encbuf[i - 1] = (uint8_t) (blockNumber >> (8 * (n - i)));
        }
        encbuf[n] = (uint8_t) n;
        encbuf[++n] = 0xFF;
        encbuf[++n] = 0xFF;
        kangaroo_twelve_f_absorb(&finalNode, encbuf, ++n);
        finalNode.state[finalNode.byteIOIndex] ^= 0x06;
    }
    finalNode.state[K12_rateInBytes - 1] ^= 0x80;
    keccak_p1600_permute_12rounds(finalNode.state);
    memcpy(output, finalNode.state, outputByteLen);
}
