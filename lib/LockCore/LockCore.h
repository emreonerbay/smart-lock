#pragma once

// The lock's rules. Knows nothing about the servo, LED or Wi-Fi.
class LockCore {
public:
  bool isLocked() const;  // is it locked right now?
  bool lock();            // returns true if the state changed
  bool unlock();          // returns true if the state changed

private:
  bool locked = true;     // start locked (fail-secure)
};