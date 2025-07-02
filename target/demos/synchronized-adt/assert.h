/*!
  @file assert.h

  @brief Minimal assert functionality that relies on a suitable
         @code{vAssertCalled} function being defined elsewhere.
*/
#ifndef ASSERT_H_
#define ASSERT_H_

// Define to trap errors during development.
extern void vAssertCalled(const char* pcFile, unsigned long ulLine);

// The assertion macro is wrapped in a do-while loop to avoid
// any possibility of an ASSERT statement picking up a
// "dangling else"
#define ASSERT(x)                                                              \
    do {                                                                       \
        if (!(x)) {                                                            \
            vAssertCalled(__FILE_NAME__, __LINE__);                            \
        }                                                                      \
    } while (0)

#endif // ASSERT_H_