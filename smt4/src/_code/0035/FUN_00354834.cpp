/* NON_MATCHING: as the Apocalypse twin FUN_00429a1c: the looked-up values take other registers, the not-found
 * branches of both lookups go the other way (retail `beq` to the report, `b` past it) and the pool words are
 * placed differently. */
#include "nn/err/Fatal.h"
#include "common.h"
#include "net/ECardParameters.h"

extern "C" {
extern const char DAT_00407e5e[]; // REDEEMABLE
extern const char DAT_00407e69[]; // REDEEMED
extern const char DAT_00407e56[]; // REVOKED
extern const char DAT_00407e72[]; // INACTIVE
extern const char DAT_00407e49[]; // GUNIT
extern const char DAT_00407e4f[]; // POINTS
}

// Translate card status and currency parameters into the native eCard result codes.
extern "C" u32 FUN_00354834(ECardResponse *response)
{
    const u32 malformed = 0xF9613903;
    const char *status = findECardParameter(response->parameters, "sys.ECardStatus");
    if (status == NULL)
        errThrowFatal(malformed, __current_pc());
    if (libc_strncmp(DAT_00407e5e, status, 11) != 0) {
        if (libc_strncmp(DAT_00407e69, status, 9) == 0)
            return 0xC8A13900;
        if (libc_strncmp(DAT_00407e56, status, 8) == 0)
            return 0xC8A13901;
        if (libc_strncmp(DAT_00407e72, status, 9) == 0)
            return 0xC8A13902;
        return malformed;
    }
    const char *currency = findECardParameter(response->parameters, "sys.ECardCurrency");
    if (currency == NULL)
        errThrowFatal(malformed, __current_pc());
    if (libc_strncmp(DAT_00407e49, currency, 6) == 0)
        return 0;
    if (libc_strncmp(DAT_00407e4f, currency, 7) == 0)
        return 0xC8A13904;
    return 0xC8A13906;
}
