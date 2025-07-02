# ENCE464 Synchronized ADT demo

A small demo of:

- Creating an "Abstract Data Type" (ADT) with an opaque structure
- Encapsulating mutexes inside an ADT to provide consistent concurrency control

The demo is built around the _Balance_ ADT, which implements a simple numerical
value that can be increased and decreased. It might represent a bank account
balance, the number of items in a store-room, or any other numerical inventory.

## What you should see

When the demo runs the current balance is printed to the OLED, along 
with a ":)". If the balance is ever "overdrawn" (more removed than was 
added) then the ":)" will become a ":(". 

The demo driver program runs several tasks that all try to make changes to
the balance. Each task individually increases the balance in increments,
and then decreases it by the same amount. Provided the synchronization is 
working correctly the balance should _never_ become overdrawn.

## What you can do

If you edit `balance/balance.h` and chance the value of `BALANCE_SYNCHRONIZED`
to 0 you will disable the locking and unlocking of mutexes that provides
synchronization between the tasks that are trying to change the balance. 
Because each task is only removing as much as it has previously added the 
balance you wouldn't expect the balance to ever become overdrawn. But 
rebuilding the demo and running it with synchronization turned _off_ should
rapidly result in a "race condition" that causes the balance to become
"overdrawn" (a ":(" will show on the OLED). 

