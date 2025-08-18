/*!
  @file balance.h

  @brief Simple synchronized ADT that contains a "balance" that might
  represent a bank account, number of resources contained in a room, or
  some other stock of objects that might enter and exit through multiple
  paths.

  The balance cannot become negative. Attempting to remove more "stock" than
  is currently in the balance will result in a 0 balance, and cause the
  balance to be permanently marked as "overdrawn" (even if it later
  has new stock added to it).

  Exists to:

  - Demonstrate using typedef and forward referencing to create an
    Abstract Data Type (ADT)
  - Demonstrate encapsulation of a mutex to form a synchronized ADT

  NOTE: Balances are dynamically allocated.

 */
#ifndef BALANCE_H_
#define BALANCE_H_

#include <stdint.h>
#include <stdbool.h>

// Set BALANCE_SYNCHRONIZED to 1 to use synchronized access to the balance.
// Set BALANCE_SYNCHRONIZED to 0 if you'd like to experiment with
// *unsynchronized* access to the ADT, which could permit race
// conditions to occur. 
#define BALANCE_SYNCHRONIZED 1

// Forward-declare the private struct and give it an externally visible name
typedef struct BalanceStruct Balance;

// Public interface ----------------------------------------------------------

//! Construct a new Balance
Balance* Balance_new(void);

//! Add an amount to the balance
//! @param self   the Balance to modify
//! @param value  the amount to add
void Balance_add(Balance* self, uint32_t value);

//! Remove an amount from the balance
//! @param self   the Balance to modify
//! @param value  the amount to remove
void Balance_remove(Balance* self, uint32_t value);

//! @return the current amount in the balance
//! @param self   the Balance to query
uint32_t Balance_getAmount(Balance* self);

//! @return true if the balance has at any point become overdrawn
//! @param self   the Balance to query
bool Balance_isOverdrawn(Balance* self);

#endif // BALANCE_H_