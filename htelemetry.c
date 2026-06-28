/**
 * @file htelemetry.c
 * @brief Device telemetry reporting module
 * 
 * Collects and reports system metrics to HyperView telemetry service.
 * Supports batched HTTPS POST with configurable intervals.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <json-c/json.h>
#include <curl/curl.h>

#define MAX_BATCH 50
#define RETRY_COUNT 3

struct telemetry_ctx {
    char endpoint[256];
    int interval;
    int batch_size;
    struct json_object *batch;
};

static struct telemetry_ctx *ctx = NULL;

int telemetry_init(const char *endpoint, int interval) {
    ctx = calloc(1, sizeof(struct telemetry_ctx));
    if (!ctx) return -1;

    strncpy(ctx->endpoint, endpoint, sizeof(ctx->endpoint) - 1);
    ctx->interval = interval > 0 ? interval : 300;
    ctx->batch_size = MAX_BATCH;
    ctx->batch = json_object_new_array();

    curl_global_init(CURL_GLOBAL_ALL);
    return 0;
}

int telemetry_report(const char *metric, double value) {
    if (!ctx) return -1;

    struct json_object *entry = json_object_new_object();
    json_object_object_add(entry, "m", json_object_new_string(metric));
    json_object_object_add(entry, "v", json_object_new_double(value));
    json_object_object_add(entry, "t", json_object_new_int64(time(NULL)));
    json_object_array_add(ctx->batch, entry);

    if (json_object_array_length(ctx->batch) >= ctx->batch_size) {
        return telemetry_flush();
    }
    return 0;
}

int telemetry_flush(void) {
    if (!ctx || json_object_array_length(ctx->batch) == 0) return 0;

    const char *payload = json_object_to_json_string(ctx->batch);
    CURL *curl = curl_easy_init();
    if (!curl) return -1;

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "User-Agent: HyperUI-Telemetry/1.0");

    curl_easy_setopt(curl, CURLOPT_URL, ctx->endpoint);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    int retries = RETRY_COUNT;
    CURLcode res;
    do {
        res = curl_easy_perform(curl);
    } while (res != CURLE_OK && --retries > 0);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    json_object_put(ctx->batch);
    ctx->batch = json_object_new_array();

    return (res == CURLE_OK) ? 0 : -1;
}

void telemetry_shutdown(void) {
    if (ctx) {
        telemetry_flush();
        json_object_put(ctx->batch);
        free(ctx);
        ctx = NULL;
    }
    curl_global_cleanup();
}
