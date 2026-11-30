#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../GlassSDK/examples/memomind-voice-capture/memomind-voice-capture.c"

static int root, children[2], created, fail_at, cleaned, subscriptions, unsubscribed;
static bool no_root, hidden, old_host;
static const char *texts[2];
static gm_plugin_system_event_callback_t callback;
static void *callback_context;
static gm_plugin_lvgl_obj_t *get_root(void) { return no_root ? NULL : (void *)&root; }
static gm_plugin_lvgl_obj_t *label(gm_plugin_lvgl_obj_t *parent) {
    assert(parent == (void *)&root);
    ++created;
    return created == fail_at ? NULL : (void *)&children[(created-1)%2];
}
static void text(gm_plugin_lvgl_obj_t *obj, const char *value) {
    texts[obj == (void *)&children[0] ? 0 : 1] = value;
}
static void align_obj(gm_plugin_lvgl_obj_t *obj, gm_plugin_lvgl_align_t a,
                      gm_plugin_lvgl_coord_t x, gm_plugin_lvgl_coord_t y) {
    assert(obj && a == GM_PLUGIN_LVGL_ALIGN_CENTER && x == 0);
    assert(y == -24 || y == 24);
}
static void clean(gm_plugin_lvgl_obj_t *obj) { assert(obj == (void *)&root); ++cleaned; }
static void hide(gm_plugin_lvgl_obj_t *obj, gm_plugin_lvgl_flag_t flag) {
    assert(obj == (void *)&root && flag == GM_PLUGIN_LVGL_FLAG_HIDDEN); hidden = true;
}
static void show(gm_plugin_lvgl_obj_t *obj, gm_plugin_lvgl_flag_t flag) {
    assert(obj == (void *)&root && flag == GM_PLUGIN_LVGL_FLAG_HIDDEN); hidden = false;
}
static void notify(bool active) {
    gm_plugin_system_event_t e = {.struct_size=sizeof(e),
        .type=GM_PLUGIN_SYSTEM_EVENT_CALL_UI, .active=active};
    callback(callback_context, &e);
}
static gm_plugin_result_t subscribe(gm_plugin_system_event_callback_t cb, void *ctx) {
    ++subscriptions; callback=cb; callback_context=ctx; notify(true); return GM_PLUGIN_OK;
}
static void unsubscribe(void) { ++unsubscribed; callback=NULL; }
static gm_plugin_system_events_extension_api_t events = {subscribe, unsubscribe};
static gm_plugin_result_t discover(gm_plugin_extension_id_t id, const void **api) {
    assert(id == GM_PLUGIN_EXTENSION_SYSTEM_EVENTS);
    *api = old_host ? NULL : &events;
    return old_host ? GM_PLUGIN_ENOTSUP : GM_PLUGIN_OK;
}
int main(void) {
    gm_plugin_lvgl_api_t ui = {.struct_size=sizeof(ui), .api_version=GM_PLUGIN_LVGL_API_MIN_VERSION,
        .root_get=get_root, .label_create=label, .label_set_text=text,
        .obj_align=align_obj, .obj_clean=clean, .obj_add_flag=hide, .obj_clear_flag=show};
    gm_plugin_host_api_t host = {.struct_size=sizeof(host), .abi_version=GM_PLUGIN_ABI_MIN_VERSION,
        .graphics={.lvgl=&ui}, .extension_get=discover};
    gm_plugin_descriptor_t p = {.struct_size=sizeof(p)};
    assert(gm_plugin_entry(NULL,&p)==GM_PLUGIN_EVERSION);
    host.abi_version=0; assert(gm_plugin_entry(&host,&p)==GM_PLUGIN_EVERSION);
    host.abi_version=GM_PLUGIN_ABI_MIN_VERSION;
    ui.label_create=NULL; assert(gm_plugin_entry(&host,&p)==GM_PLUGIN_ENOTSUP); ui.label_create=label;
    assert(gm_plugin_entry(&host,&p)==GM_PLUGIN_OK);
    assert(p.struct_size==sizeof(p) && created==0 && !callback);
    assert(p.on_start(NULL)==GM_PLUGIN_OK && hidden);
    assert(strcmp(texts[0],"Hello World")==0 && strcmp(texts[1],"SDK Ready")==0);
    notify(false); assert(!hidden); notify(true); assert(hidden);
    p.on_stop(NULL); assert(!hidden && !callback && cleaned==1);
    created=0; fail_at=2;
    assert(p.on_start(NULL)==GM_PLUGIN_ENOMEM && !callback && !hidden && cleaned==2);
    fail_at=0; no_root=true;
    assert(p.on_start(NULL)==GM_PLUGIN_ESTATE && !callback);
    no_root=false; old_host=true; created=0;
    assert(p.on_start(NULL)==GM_PLUGIN_OK && !callback); p.on_stop(NULL);
    old_host=false; created=0;
    assert(p.on_start(NULL)==GM_PLUGIN_OK); p.on_stop(NULL);
    assert(subscriptions==unsubscribed);
    puts("PASS: Host rejection, exact text, call UI yield/restore, cleanup after partial start, missing root, optional-extension fallback, restart");
}
