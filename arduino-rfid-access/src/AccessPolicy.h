#pragma once

#include <string.h>

struct AccessDecision {
  bool granted;
  const char* reason;
};

class AccessPolicy {
 public:
  AccessDecision evaluate(const char* uid) const {
    for (const char* allowedUid : allowedUids) {
      if (strcmp(uid, allowedUid) == 0) return {true, "authorized"};
    }
    return {false, "unknown-card"};
  }

 private:
  // Substitua pelos UIDs dos cartões do seu ambiente.
  const char* const allowedUids[3] = {
      "DE AD BE EF", "12 34 56 78", "AA BB CC DD"
  };
};
