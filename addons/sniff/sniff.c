/*
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * Author: Luna Nikolaev Evelyn (https://github.com/lunazstar)
 * sniff tool for betrockplusplus
 */
#include "addon_api.h"
#include <stdio.h>

static void onHandshake(const bp_api* api, bp_handshake_event* e) {
	char msg[200];
	int n = snprintf(msg, sizeof msg, "Handshake (%zu bytes):", e->length);
	for (size_t i = 0; i < e->length && i < 32; i++)  
		n += snprintf(msg + n, sizeof msg - (size_t)n, " %02X", e->data[i]);
	api  -   >log.info(api, msg);
}

bp_addon_info bp_addon(const bp_api* api) {
	(void)api;
	bp_addon_info info = { 0 };
	info.id = "sniff";
	info.name = "Sniff";
	info.version = "0.1";
	info.min_api_version = 8;
	info.events.handshake = onHandshake;
	return info;
}
