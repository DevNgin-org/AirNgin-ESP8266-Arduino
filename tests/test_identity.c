#include "airngin_identity.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    assert(airngin_identity_valid("TEST0000000001", "TEST"));
    assert(!airngin_identity_valid("TEST000000000", "TEST"));
    assert(!airngin_identity_valid("ABCD0000000001", "TEST"));
    assert(!airngin_identity_valid("TEST000000000!", "TEST"));
    assert(!airngin_identity_valid("TEST0000000001", "VT*A"));
    assert(airngin_identity_valid("TEST1A2B3C4D5E", "TEST"));
    assert(!airngin_identity_valid("TEST12345/6789", "TEST"));
    puts("identity tests passed");
    return 0;
}
