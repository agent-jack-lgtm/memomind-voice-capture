#include "call_ui.h"

/* MemoMind Voice Capture 0.1.0: local display only. */
static example_call_ui_t s_call_ui;
static const gm_plugin_lvgl_api_t *s_ui;

static void plugin_stop(void *context)
{
    (void)context;
    gm_plugin_lvgl_obj_t *root = s_call_ui.root;
    example_call_ui_stop(&s_call_ui);
    if (root != NULL) s_ui->obj_clean(root);
}

static gm_plugin_result_t plugin_start(void *context)
{
    gm_plugin_result_t result;
    gm_plugin_lvgl_obj_t *title;
    gm_plugin_lvgl_obj_t *status;
    (void)context;
    result = example_call_ui_start(&s_call_ui);
    if (result != GM_PLUGIN_OK) {
        plugin_stop(NULL);
        return result;
    }
    if (s_call_ui.root == NULL) {
        plugin_stop(NULL);
        return GM_PLUGIN_ESTATE;
    }
    title = s_ui->label_create(s_call_ui.root);
    status = s_ui->label_create(s_call_ui.root);
    if (title == NULL || status == NULL) {
        plugin_stop(NULL);
        return GM_PLUGIN_ENOMEM;
    }
    s_ui->label_set_text(title, "Hello World");
    s_ui->obj_align(title, GM_PLUGIN_LVGL_ALIGN_CENTER, 0, -24);
    s_ui->label_set_text(status, "SDK Ready");
    s_ui->obj_align(status, GM_PLUGIN_LVGL_ALIGN_CENTER, 0, 24);
    return GM_PLUGIN_OK;
}

gm_plugin_result_t gm_plugin_entry(const gm_plugin_host_api_t *host,
                                    gm_plugin_descriptor_t *plugin)
{
    const gm_plugin_lvgl_api_t *ui;
    if (host == NULL || plugin == NULL ||
        host->struct_size < GM_PLUGIN_HOST_API_MIN_SIZE ||
        !GM_PLUGIN_VERSION_COMPATIBLE(host->abi_version, GM_PLUGIN_ABI_MIN_VERSION) ||
        plugin->struct_size < GM_PLUGIN_DESCRIPTOR_MIN_SIZE)
        return GM_PLUGIN_EVERSION;
    ui = host->graphics.lvgl;
    if (ui == NULL || ui->struct_size < GM_PLUGIN_LVGL_API_MIN_SIZE ||
        !GM_PLUGIN_VERSION_COMPATIBLE(ui->api_version, GM_PLUGIN_LVGL_API_MIN_VERSION))
        return GM_PLUGIN_EVERSION;
    if (ui->root_get == NULL || ui->label_create == NULL ||
        ui->label_set_text == NULL || ui->obj_align == NULL ||
        ui->obj_clean == NULL || ui->obj_add_flag == NULL ||
        ui->obj_clear_flag == NULL)
        return GM_PLUGIN_ENOTSUP;
    s_ui = ui;
    s_call_ui.host = host;
    /* Preserve the Host's descriptor capacity; initialize all callbacks. */
    plugin->abi_version = GM_PLUGIN_ABI_MIN_VERSION;
    plugin->context = NULL;
    plugin->on_load = NULL;
    plugin->on_start = plugin_start;
    plugin->on_resume = NULL;
    plugin->on_loop = NULL;
    plugin->on_event = NULL;
    plugin->on_suspend = NULL;
    plugin->on_stop = plugin_stop;
    plugin->on_unload = NULL;
    return GM_PLUGIN_OK;
}
