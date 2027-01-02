#include "LockCore.h"

bool LockCore::isLocked() const {
  return locked;
}

bool LockCore::lock() {
  if (locked) return false;  // already locked, nothing to do
  locked = true;
  return true;
}

bool LockCore::unlock() {
  if (!locked) return false;  // already unlocked, nothing to do
  locked = false;
  return true;
}