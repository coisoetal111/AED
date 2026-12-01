#include "Connect.h"

int cmpConnect(const void *x, const void *y) {
  Connect *l = (Connect *)x;
  Connect *r = (Connect *)y;
  if (l->City_in != r->City_in) return l->City_in - r->City_in;
  return l->City_out - r->City_out;
}

void ResetLigs(Connect *ligs) {
  for (int i = 0; ligs[i].seen != -1; i++) ligs[i].seen = 0;
}