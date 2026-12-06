/*
 * Kø for hendelser (vanning, alarmer) som skal sendes til serveren.
 * Hendelsene er ferdige JSON-strenger.
 */
#ifndef EVENTS_H
#define EVENTS_H

#include <stddef.h>

#define APP_EVENT_MAX_LEN 128

/* printf-stil: app_event_post("{\"type\":\"low_water\"}"); */
void app_event_post(const char *fmt, ...);

/* Kopierer neste hendelse uten å fjerne den. Returnerer 0 hvis det fantes en. */
int app_event_peek(char *buf, size_t len);

/* Fjerner neste hendelse (kalles når den er sendt). */
void app_event_drop(void);

#endif
