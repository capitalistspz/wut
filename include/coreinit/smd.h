#pragma once
#include <wut.h>
#include <coreinit/mutex.h>

/**
 * \defgroup coreinit_smd SMD
 * \ingroup coreinit
 *
 * IOS <-> PPC message dequeue
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SmdVectorSpec SmdVectorSpec;
typedef struct SmdVector SmdVector;
typedef struct SmdElement SmdElement;
typedef struct SmdReceiveData SmdReceiveData;
typedef struct SmdInterface SmdInterface;
typedef struct SmdCtrlTable SmdCtrlTable;
typedef struct SmdPpcCtrlTableVectors SmdPpcCtrlTableVectors;
typedef struct SmdPpc SmdPpc;
typedef struct SmdSimpleBufPool SmdSimpleBufPool;

typedef enum SmdError
{
   SMD_SUCCESS                 = 0,
   SMD_ERROR_NOT_OPEN          = -786446,
   SMD_ERROR_INVALID_STATE     = -786445,
   SMD_ERROR_ALREADY_FREE      = -786443,
   SMD_ERROR_ALLOC_FAILED      = -786442,
   SMD_ERROR_INVALID_BUF       = -786441,
   SMD_ERROR_INVALID_ARG       = -786439,
   SMD_ERROR_EMPTY             = -786437,
   SMD_ERROR_FULL              = -786436,
   SMD_ERROR_INVALID_SMD       = -786435,
   SMD_ERROR_INVALID_VECTORS   = -786434,
   SMD_ERROR_TOO_LARGE         = -786433,
   SMD_ERROR_INVALID_ELEM_TYPE = -786432,
} SmdError;

typedef enum SmdLockType
{
   //! Locking is done with a mutex
   SMD_LOCK_TYPE_MUTEX              = 0,
   //! Locking is done by disabling interrupts
   SMD_LOCK_TYPE_DISABLE_INTERRUPTS = 1,
   //! No locking is done
   SMD_LOCK_TYPE_NONE               = 2,
} SmdLockType;

typedef enum SmdPpcState
{
   SMD_PPC_STATE_INVALID     = 0,
   SMD_PPC_STATE_INITIALIZED = 1,
   SMD_PPC_STATE_CLOSED      = 2,
   SMD_PPC_STATE_OPENED      = 3,
} SmdPpcState;

typedef enum SmdInterfaceState
{
   SMD_INTERFACE_INITIALIZED  = 0x1111,
   SMD_INTERFACE_STATE_OPENED = 0x2222,
   SMD_INTERFACE_STATE_CLOSED = 0x3333,
} SmdInterfaceState;

typedef enum SmdElementType
{
   SMD_ELEMENT_TYPE_MESSAGE     = 0,
   SMD_ELEMENT_TYPE_VECTOR_SPEC = 1,
   SMD_ELEMENT_TYPE_VECTOR      = 2,
} SmdElementType;

struct SmdVectorSpec
{
   void *ptr;
   uint32_t size;
};
WUT_CHECK_OFFSET(SmdVectorSpec, 0x00, ptr);
WUT_CHECK_OFFSET(SmdVectorSpec, 0x04, size);
WUT_CHECK_SIZE(SmdVectorSpec, 0x8);

struct SmdVector
{
   uint32_t command;
   int32_t count;
   SmdVectorSpec vecs[4];
};
WUT_CHECK_OFFSET(SmdVector, 0x00, command);
WUT_CHECK_OFFSET(SmdVector, 0x04, count);
WUT_CHECK_OFFSET(SmdVector, 0x08, vecs);
WUT_CHECK_SIZE(SmdVector, 0x28);

struct SmdElement
{
   SmdElementType type;
   uint32_t size;
   union
   {
      uint8_t data[0xf8];
      SmdVector spec;
      uint32_t vectorPaddr;
   };
};
WUT_CHECK_OFFSET(SmdElement, 0x00, type);
WUT_CHECK_OFFSET(SmdElement, 0x04, size);
WUT_CHECK_OFFSET(SmdElement, 0x08, data);
WUT_CHECK_OFFSET(SmdElement, 0x08, spec);
WUT_CHECK_OFFSET(SmdElement, 0x08, vectorPaddr);
WUT_CHECK_SIZE(SmdElement, 0x100);

struct SmdReceiveData
{
   SmdElementType type;
   uint32_t size;
   union
   {
      uint8_t message[0x80];
      SmdVector spec;
      SmdVector *vector;
   };
};
WUT_CHECK_OFFSET(SmdReceiveData, 0x00, type);
WUT_CHECK_OFFSET(SmdReceiveData, 0x04, size);
WUT_CHECK_OFFSET(SmdReceiveData, 0x08, message);
WUT_CHECK_OFFSET(SmdReceiveData, 0x08, spec);
WUT_CHECK_OFFSET(SmdReceiveData, 0x08, vector);
WUT_CHECK_SIZE(SmdReceiveData, 0x88);

struct SmdInterface
{
   SmdInterfaceState state;
   WUT_PADDING_BYTES(0x7C);
   uint32_t elementCount;
   WUT_PADDING_BYTES(0x7C);
   int32_t readOffset;
   WUT_PADDING_BYTES(0x7C);
   int32_t writeOffset;
   WUT_PADDING_BYTES(0x7C);
   uint32_t bufPaddr;
   WUT_PADDING_BYTES(0x7C);
};
WUT_CHECK_OFFSET(SmdInterface, 0x000, state);
WUT_CHECK_OFFSET(SmdInterface, 0x080, elementCount);
WUT_CHECK_OFFSET(SmdInterface, 0x100, readOffset);
WUT_CHECK_OFFSET(SmdInterface, 0x180, writeOffset);
WUT_CHECK_OFFSET(SmdInterface, 0x200, bufPaddr);
WUT_CHECK_SIZE(SmdInterface, 0x280);

struct SmdCtrlTable
{
   char name[0x10];
   uint32_t reusedCount;
   WUT_PADDING_BYTES(0x6C);
   SmdInterface iosInterface;
   WUT_PADDING_BYTES(0x40);
   SmdInterface ppcInterface;
   WUT_PADDING_BYTES(0x40);
};
WUT_CHECK_OFFSET(SmdCtrlTable, 0x000, name);
WUT_CHECK_OFFSET(SmdCtrlTable, 0x010, reusedCount);
WUT_CHECK_OFFSET(SmdCtrlTable, 0x080, iosInterface);
WUT_CHECK_OFFSET(SmdCtrlTable, 0x340, ppcInterface);
WUT_CHECK_SIZE(SmdCtrlTable, 0x600);

struct SmdPpcCtrlTableVectors
{
   SmdCtrlTable *ctrlTable;
   uint32_t ctrlTableSize;
   SmdElement *writeBuf;
   uint32_t writeBufSize;
   SmdElement *readBuf;
   uint32_t readBufSize;
};
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x00, ctrlTable);
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x04, ctrlTableSize);
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x08, writeBuf);
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x0C, writeBufSize);
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x10, readBuf);
WUT_CHECK_OFFSET(SmdPpcCtrlTableVectors, 0x14, readBufSize);
WUT_CHECK_SIZE(SmdPpcCtrlTableVectors, 0x18);

struct SmdPpc
{
   SmdPpc *self;
   SmdCtrlTable *ctrlTable;
   SmdLockType lockType;
   OSMutex mutex;
   uint32_t messageCount;
   SmdElement *writeBuf;
   SmdElement *readBuf;
   SmdPpcState state;
   WUT_PADDING_BYTES(0x38);
};
WUT_CHECK_OFFSET(SmdPpc, 0x00, self);
WUT_CHECK_OFFSET(SmdPpc, 0x04, ctrlTable);
WUT_CHECK_OFFSET(SmdPpc, 0x08, lockType);
WUT_CHECK_OFFSET(SmdPpc, 0x0C, mutex);
WUT_CHECK_OFFSET(SmdPpc, 0x38, messageCount);
WUT_CHECK_OFFSET(SmdPpc, 0x3C, writeBuf);
WUT_CHECK_OFFSET(SmdPpc, 0x40, readBuf);
WUT_CHECK_OFFSET(SmdPpc, 0x44, state);
WUT_CHECK_SIZE(SmdPpc, 0x80);

struct SmdSimpleBufPool
{
   SmdSimpleBufPool *self;
   OSMutex mutex;
   void *poolData;
   uint32_t poolDataSize;
   SmdLockType lockType;
   uint32_t allocSize;
   uint32_t realAllocSize;
   uint32_t maxAllocCount;
   void *allocPoolStart;
   void *allocPoolEnd;
   uint32_t elementsIn;
   uint32_t freeErrorCount;
   WUT_PADDING_BYTES(0x28);
};
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x00, self);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x04, mutex);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x30, poolData);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x34, poolDataSize);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x38, lockType);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x3C, allocSize);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x40, realAllocSize);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x44, maxAllocCount);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x48, allocPoolStart);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x4C, allocPoolEnd);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x50, elementsIn);
WUT_CHECK_OFFSET(SmdSimpleBufPool, 0x54, freeErrorCount);
WUT_CHECK_SIZE(SmdSimpleBufPool, 0x80);

/**
 * Create and initialize an SMD
 * \param buf buffer for the SMD to be allocated from
 * \param bufSize size of buf
 * \param messageCount maximum number of messages the SMD can hold in one direction,
 * each message in buf has a size equal to sizeof(SmdElement)
 * \param name id of the SMD
 * \param lockType type of locking mechanism the SMD uses
 * \return a new SMD on success, or NULL on failure
 */
SmdPpc *
smdPpcInit(void *buf,
           uint32_t bufSize,
           uint32_t messageCount,
           const char *name,
           SmdLockType lockType);

/**
 * Get an SMD's control table and buffers
 * \param smd target SMD
 * \param outVectors result
 * \return SMD_SUCCESS - on success
 * \return SMD_ERROR_INVALID_STATE - smd is not initialized, opened or closed
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 */
SmdError
smdPpcGetCtrlTableVectors(const SmdPpc *smd,
                          SmdPpcCtrlTableVectors *outVectors);

/**
 * Open the SMD
 * \param smd target SMD
 * \return SMD_SUCCESS - on success
 * \return SMD_ERROR_INVALID_STATE - in invalid state
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 * \see smdPpcClose
 */
SmdError
smdPpcOpen(SmdPpc *smd);

/**
 * Close the SMD
 * \param smd target SMD
 * \return SMD_SUCCESS - on success
 * \return SMD_ERROR_INVALID_STATE - in invalid state
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 * \see smdPpcOpen
 */
SmdError
smdPpcClose(SmdPpc *smd);

/**
 * Get the state of the SMD interfaces
 * \param smd target SMD
 * \param [out] outPpcState state of the smdPpc
 * \param [out] outIosState state of the associated smdIos
 * \return SMD_SUCCESS - successfully got state
 * \return SMD_ERROR_INVALID_STATE - in invalid state
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 */
SmdError
smdPpcGetInterfaceState(SmdPpc *smd,
                        SmdInterfaceState *outPpcState,
                        SmdInterfaceState *outIosState);

/**
 * Receive one message from the IOS via SMD queue
 * \param smd target SMD
 * \param [out] data received data
 * \return SMD_SUCCESS - successfully received one message
 * \return SMD_ERROR_NOT_OPEN - SMD is not open
 * \return SMD_ERROR_EMPTY - SMD queue is empty
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 * \return SMD_ERROR_INVALID_VECTORS - received vector spec with invalid vector count
 */
SmdError
smdPpcReceive(SmdPpc *smd,
              SmdReceiveData *data);

/**
 * Send one message to the IOS via SMD queue
 * \param smd target SMD
 * \param messageBuf buffer of message to send
 * \param messageSize number of bytes in the message
 * \return SMD_SUCCESS - successfully sent one message
 * \return SMD_ERROR_NOT_OPEN - SMD is not open
 * \return SMD_ERROR_FULL - SMD queue is full
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 * \return SMD_ERROR_MSG_TOO_LARGE - message is more than 0x80 bytes
 */
SmdError
smdPpcSendMessage(SmdPpc *smd,
                  const void *messageBuf,
                  uint32_t messageSize);

/**
 * Send vector specs to the IOS via SMD queue
 * \param smd target SMD
 * \param command
 * \param specs array of vector specs
 * \param specsCount number of vector specs
 * \return SMD_SUCCESS - successfully sent all vector specs
 * \return SMD_ERROR_NOT_OPEN - SMD is not open
 * \return SMD_ERROR_FULL - SMD queue is full
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 * \return SMD_ERROR_INVALID_VECTORS - tried to send more than 4 vector specs
 */
SmdError
smdPpcSendVectorSpec(SmdPpc *smd,
                     uint32_t command,
                     const SmdVectorSpec *specs,
                     int32_t specsCount);

/**
 * Send a vector to the IOS via SMD queue
 * \param smd target SMD
 * \param vector vector to send
 * \return SMD_SUCCESS - successfully sent one vector
 * \return SMD_ERROR_NOT_OPEN - SMD is not open
 * \return SMD_ERROR_FULL - SMD queue is full
 * \return SMD_ERROR_INVALID_SMD - SMD is not valid
 */
SmdError
smdPpcSendVector(SmdPpc *smd,
                 const SmdVector *vector);
/**
 * Create a simple buffer pool
 * \param poolData buffer to allocate from
 * \param poolDataSize size of the poolData buffer
 * \param allocSize size of each allocation
 * \param allocCount maximum number of allocations
 * \param lockType type of locking mechanism the pool uses
 * \return a new pool on success, or NULL on failure
 */
SmdSimpleBufPool *
smdSimpleBufPoolCreate(void *poolData,
                       uint32_t poolDataSize,
                       uint32_t allocSize,
                       uint32_t allocCount,
                       SmdLockType lockType);

/**
 * Allocate from an SmdSimpleBufPool
 * \param pool target pool
 * \param [out] outAlloc pointer to allocation
 * \return SMD_SUCCESS - successfully allocated
 * \return SMD_ERROR_INVALID_BUF - buf pool is not valid
 * \return SMD_ERROR_ALLOC_FAILED - allocation failed
 * \note Allocation is at least the size specified in smdSimpleBufPoolCreate
 */
SmdError
smdSimpleBufAlloc(SmdSimpleBufPool *pool,
                  void **outAlloc);

/**
 * Allocate from an SmdSimpleBufPool
 * \param pool target pool
 * \param alloc pointer to allocation
 * \return SMD_SUCCESS - successfully allocated
 * \return SMD_ERROR_INVALID_BUF - buf pool is not valid
 * \return SMD_ERROR_ALREADY_FREE - allocation failed
 */
SmdError
smdSimpleBufFree(SmdSimpleBufPool *pool,
                 void *alloc);

/**
 * Get alloc and free statistics
 * \param pool target pool
 * \param [out] allocCount number of allocations
 * \param [out] freeErrorCount number of failed frees
 * \return SMD_SUCCESS - successfully allocated
 * \return SMD_ERROR_INVALID_BUF - buf pool is not valid
 * \return SMD_ERROR_ALREADY_FREE - allocation failed
 */
SmdError
smdSimpleBufGetStatistics(SmdSimpleBufPool *pool,
                          uint32_t *allocCount,
                          uint32_t *freeErrorCount);

#ifdef __cplusplus
}
#endif

/** @} */
