/*
 * libbgdcore - compras (Android). Fuera de Android no hacen nada.
 */
#ifndef BGDCORE_IAP_H
#define BGDCORE_IAP_H

#include <stdint.h>
#include "export.h"

/* eventos (los envía IAPModule.java) */
#define BGC_IAP_EVENT_NONE             0
#define BGC_IAP_EVENT_SETUP_OK         1
#define BGC_IAP_EVENT_SETUP_FAIL       2
#define BGC_IAP_EVENT_PURCHASE_OK      3
#define BGC_IAP_EVENT_PURCHASE_CANCEL  4
#define BGC_IAP_EVENT_PURCHASE_FAIL    5
#define BGC_IAP_EVENT_CONSUME_OK       6
#define BGC_IAP_EVENT_CONSUME_FAIL     7

#ifdef __cplusplus
extern "C" {
#endif
BGC_API int64_t bgc_iap_initialize(void);
BGC_API int64_t bgc_iap_purchase(const char *sku);
BGC_API int64_t bgc_iap_consume(const char *token);
BGC_API int64_t bgc_iap_poll_event(void);
BGC_API const char *bgc_iap_get_price(const char *sku);
BGC_API const char *bgc_iap_get_last_purchase_sku(void);
BGC_API const char *bgc_iap_get_last_purchase_token(void);
#ifdef __cplusplus
}
#endif

#endif
