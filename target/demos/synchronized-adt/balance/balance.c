#include <stdint.h>

// FreeRTOS includes
#include <FreeRTOS.h>
#include <semphr.h>

// Local includes
#include "assert.h"
#include "balance.h"

// Define the content of the Balance struct
struct BalanceStruct {
    uint32_t amount;
    bool overdrawn;
    SemaphoreHandle_t mutex;
};

// Internal prototypes --------------------------------------------------------
static void lock(Balance* self);
static void unlock(Balance* self);

// Public implementation ------------------------------------------------------

Balance* Balance_new(void) {
    // Dynamically allocate the struct and mutex
    Balance* balance = (Balance*)pvPortCalloc(1, sizeof(Balance));
    SemaphoreHandle_t mutex = xSemaphoreCreateMutex();

    // If there's not enough memory to allocate the balance then
    // something is badly wrong with our program...
    ASSERT(balance != nullptr && mutex != nullptr);

    balance->mutex = mutex;
    balance->amount = 0;
    balance->overdrawn = false;

    return balance;
}

// Each of the functions below begins any access to the internal
// state of the balance by locking the balance mutex, and ends by unlocking
// the mutex. 

void Balance_add(Balance* self, uint32_t value) {
    ASSERT(self != nullptr);
    lock(self);
    self->amount += value;
    unlock(self);
}

void Balance_remove(Balance* self, uint32_t value) {
    ASSERT(self != nullptr);
    lock(self);
    if (value > self->amount) {
        self->overdrawn = true;
        self->amount = 0;
    } else {
        self->amount -= value;
    }
    unlock(self);
}

uint32_t Balance_getAmount(Balance* self) {
    ASSERT(self != nullptr);
    lock(self);
    uint32_t localAmount = self->amount;
    unlock(self);
    return localAmount;
}

bool Balance_isOverdrawn(Balance* self) {
    ASSERT(self != nullptr);
    lock(self);
    bool localOverdrawn = self->overdrawn;
    unlock(self);
    return localOverdrawn;
}

// Internal helpers ----------------------------------------------------------

// Making these separate functions saves repetitive code, and provides a single
// place to manage the concurrency control.
// Making the functions `inline` avoids any stack overhead
static inline void lock(Balance* self) {
#if BALANCE_SYNCHRONIZED
    xSemaphoreTake(self->mutex, portMAX_DELAY);
#endif
}

static inline void unlock(Balance* self) {
#if BALANCE_SYNCHRONIZED
    xSemaphoreGive(self->mutex);
#endif
}