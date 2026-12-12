// https://github.com/oov/aviutl2_plugin_sdk_for_c
// The MIT License / Copyright (c) 2025 oov
#pragma once

// This file based on filter2.h from AviUtl ExEdit2 Plugin SDK
// LICENSE: The MIT License / Copyright (c) 2025 Kenkun

// Filter plugins must export the following functions for the host to call:
//
// Required entry point returning the filter definition
//   struct aviutl2_filter_plugin_table *GetFilterPluginTable(void)
//
// Optional function to get required host version number
//   uint32_t RequiredVersion() - Returns the required host application version number
//
// Optional plugin DLL initialization function (version is the host application version)
//   bool InitializePlugin(uint32_t version)
//
// Optional plugin DLL uninitialization function
//   void UninitializePlugin(void)
//
// Optional logger initialization function (see aviutl2_logger2.h). Called before InitializePlugin()
//   void InitializeLogger(struct aviutl2_log_handle *logger)
//
// Optional config initialization function (see aviutl2_config2.h). Called before InitializePlugin()
//   void InitializeConfig(struct aviutl2_config_handle *config)
//
// Optional cache initialization function (see aviutl2_cache2.h)
//   void InitializeCache(struct aviutl2_cache_handle *cache)

#include <stdbool.h>
#include <stdint.h>

struct ID3D11Texture2D;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct IDWriteFont;
struct aviutl2_edit_section;

/**
 * DirectXMath XMMATRIX forward declaration
 * The matrix is opaque when used from C
 */
struct aviutl2_xmmatrix;

/**
 * Object handle
 */
#ifndef AVIUTL2_OBJECT_HANDLE_DEFINED
#define AVIUTL2_OBJECT_HANDLE_DEFINED
typedef void *aviutl2_object_handle;
#endif

/**
 * Effect handle
 */
#ifndef AVIUTL2_EFFECT_HANDLE_DEFINED
#define AVIUTL2_EFFECT_HANDLE_DEFINED
typedef void *aviutl2_effect_handle;
#endif

/**
 * RGBA 32-bit structure
 */
#ifndef AVIUTL2_PIXEL_RGBA_DEFINED
#define AVIUTL2_PIXEL_RGBA_DEFINED
struct aviutl2_pixel_rgba {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
};
#endif

static inline struct aviutl2_pixel_rgba aviutl2_pixel_rgba_from_code(int code) {
  struct aviutl2_pixel_rgba color = {
    (uint8_t)((code >> 16) & 0xff),
    (uint8_t)((code >> 8) & 0xff),
    (uint8_t)(code & 0xff),
    255,
  };
  return color;
}

/**
 * XYZ structure
 */
struct aviutl2_vector_xyz {
  float x;
  float y;
  float z;
};

/**
 * Setting names must be unique within each filter (only for items whose values are saved).
 * Specifying a setting name like 'yyy::xxx' displays only the part after the last '::' ('xxx') in the settings screen.
 */

/**
 * Track bar filter item
 */
struct aviutl2_filter_item_track {
  /**
   * Setting type (L"track2")
   * Backward compatibility with previous type L"track" is supported
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value when filter function is called
   */
  double value;

  /**
   * Minimum value
   */
  double const s;

  /**
   * Maximum value
   */
  double const e;

  /**
   * Setting step (1.0 / 0.1 / 0.01 / 0.001 )
   * Note: Values of 0.0001 or less can also be specified, but will be adjusted according to the min/max range
   */
  double const step;

  /**
   * Zero value display name
   * String displayed on the track bar when the value is 0
   */
  wchar_t const *zero_display;

  /**
   * Operation scale factor
   * Scale factor of track bar operation range relative to the setting value range
   */
  double const slider_ratio;
};

/**
 * Track bar group filter item
 * Track group supports only 2 or 3 track items
 */
struct aviutl2_filter_item_track_group {
  /**
   * Setting type (L"trackgroup")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Track item group
   * Null-terminated list of pointers to aviutl2_filter_item_track
   */
  struct aviutl2_filter_item_track **tracks;
};

/**
 * Check box filter item
 */
struct aviutl2_filter_item_check {
  /**
   * Setting type (L"check")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value when filter function is called
   */
  bool value;
};

/**
 * Check box filter item (per section)
 */
struct aviutl2_filter_item_check_section {
  /**
   * Setting type (L"checksection2")
   * Backward compatibility with previous type L"checksection" is supported
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value when filter function is called
   */
  bool value;

  /**
   * Initial value of per-section setting
   */
  bool const multi_section;
};

enum aviutl2_filter_item_color_flag {
  aviutl2_filter_item_color_flag_use_undefined = 1, /**< Whether to use unspecified */
  aviutl2_filter_item_color_flag_use_alpha_channel = 8, /**< Whether to use alpha values */
};

/**
 * Color picker filter item
 * Example:
 *   struct aviutl2_filter_item_color color = {
 *     L"color2", L"Color", { 0xffffffff }, 0, false
 *   };
 */
struct aviutl2_filter_item_color {
  /**
   * Setting type (L"color2")
   * Backward compatibility with previous type L"color" is supported
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Color value
   * Accessible as uint32_t code or as separate components
   * Updated to current value when the filter function is called
   */
  union {
    /**
     * Color value as 32-bit integer
     */
    uint32_t code;

    /**
     * Color value as individual components
     */
    struct {
      uint8_t b;
      uint8_t g;
      uint8_t r;
      uint8_t a;
    };
  } value;

  /**
   * Setting flags (aviutl2_filter_item_color_flag)
   */
  int const flag;

  /**
   * Whether the color is unspecified
   * Updated when the filter function is called if aviutl2_filter_item_color_flag_use_undefined is set
   */
  bool is_undefined;
};

/** Get the color value as an aviutl2_pixel_rgba structure */
static inline struct aviutl2_pixel_rgba
aviutl2_filter_item_color_get_color(struct aviutl2_filter_item_color const *item) {
  struct aviutl2_pixel_rgba color = {
    item->value.r,
    item->value.g,
    item->value.b,
    item->value.a,
  };
  return color;
}

/**
 * Color list filter item
 * The maximum number of colors is specified by the capacity argument.
 * Setting names after the first can be specified separated by "|". If fewer names than the maximum are specified, the last name is used.
 * Default color values are specified as a variable number of arguments.
 * In C, declare this item with AVIUTL2_FILTER_ITEM_COLOR_LIST(N), where N is the maximum number of colors.
 * Example:
 *   AVIUTL2_FILTER_ITEM_COLOR_LIST(8) colorlist = {
 *     L"colorlist", L"Base color|Intermediate color", 0, 8, 1,
 *     { { { 255, 255, 255, 255 }, 0, 0 } }
 *   };
 */
struct aviutl2_filter_item_color_list_value {
  /** Setting value */
  struct aviutl2_pixel_rgba color;

  /** Position (0 to 10000) */
  unsigned int position : 31;

  /** Whether the color is unspecified */
  unsigned int is_undefined : 1;
};

static inline struct aviutl2_filter_item_color_list_value
aviutl2_filter_item_color_list_value_default(void) {
  struct aviutl2_filter_item_color_list_value value = { { 0, 0, 0, 255 }, 0, 0 };
  return value;
}

static inline struct aviutl2_filter_item_color_list_value
aviutl2_filter_item_color_list_value_from_color(struct aviutl2_pixel_rgba color) {
  struct aviutl2_filter_item_color_list_value value = { color, 0, 0 };
  return value;
}

/** Get position as a value from 0.0 to 100.0 */
static inline float aviutl2_filter_item_color_list_value_get_position(
    struct aviutl2_filter_item_color_list_value const *value) {
  return value->position / 100.0f;
}

enum aviutl2_filter_item_color_list_flag {
  aviutl2_filter_item_color_list_flag_use_undefined = 1, /**< Whether to use unspecified */
  aviutl2_filter_item_color_list_flag_use_position = 2, /**< Whether to use color positions */
  aviutl2_filter_item_color_list_flag_fixed_color_num = 4, /**< Whether to fix the number of colors */
  aviutl2_filter_item_color_list_flag_use_alpha_channel = 8, /**< Whether to use alpha values */
};

#define AVIUTL2_FILTER_ITEM_COLOR_LIST(N) \
  struct { \
    wchar_t const *type; /* Setting type (L"colorlist") */ \
    wchar_t const *name; /* Setting name */ \
    int const flag; /* Setting flags (aviutl2_filter_item_color_list_flag) */ \
    int const max_num; /* Maximum number of colors */ \
    int num; /* Number of colors; updated when filter function is called */ \
    struct aviutl2_filter_item_color_list_value value[N]; /* Color values; updated when filter function is called */ \
  }

/**
 * Select list filter item
 */
struct aviutl2_filter_item_select {
  /**
   * Setting type (L"select")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value when filter function is called
   */
  int value;

  /**
   * Selection list item
   */
  struct aviutl2_filter_item_select_item {
    /**
     * Selection name
     */
    wchar_t const *name;

    /**
     * Selection value
     */
    int value;
  } *list;
};

/**
 * Font selection filter item
 * Example: struct aviutl2_filter_item_font font = { L"font", L"Font", L"MS UI Gothic" };
 */
struct aviutl2_filter_item_font {
  /** Setting type (L"font") */
  wchar_t const *type;

  /** Setting name */
  wchar_t const *name;

  /** Setting value; updated to a pointer to the current value when the filter function is called */
  wchar_t const *value;
};

/**
 * Figure selection filter item
 * Example: struct aviutl2_filter_item_figure figure = { L"figure", L"Figure", L"Triangle" };
 */
struct aviutl2_filter_item_figure {
  /** Setting type (L"figure") */
  wchar_t const *type;

  /** Setting name */
  wchar_t const *name;

  /** Setting value; updated to a pointer to the current value when the filter function is called */
  wchar_t const *value;
};

/**
 * File path filter item
 */
struct aviutl2_filter_item_file {
  /**
   * Setting type (L"file")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value when filter function is called
   */
  wchar_t const *value;

  /**
   * File filter
   */
  wchar_t const *filefilter;
};

/**
 * Generic data filter item (non-UI item)
 * Allows the filter procedure to share arbitrary data blocks
 * Note: Does not create an Undo point or set the edited flag
 * Note: Saved generic data is initialized to the default value when empty
 * The data size can be changed with set_filter_item_data_size() in the filter procedure
 */
struct aviutl2_filter_item_data {
  /**
   * Setting type (L"data")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Pointer to data block, updated to current value during filter processing
   */
  void *value;

  /**
   * Size of data block in bytes (16 KB or less)
   */
  int size;
};

/**
 * Settings group filter item
 * Groups subsequent setting items
 * Set name to empty to define the end of a group
 */
struct aviutl2_filter_item_group {
  /**
   * Setting type (L"group")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Default visibility state
   */
  bool const default_visible;
};

/**
 * Button filter item
 * The callback uses the same argument format as get_object_item_value() in plugin2.h
 */
struct aviutl2_filter_item_button {
  /**
   * Setting type (L"button")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Callback function when button is pressed
   * Setting values of each setting item are updated when this callback is invoked
   */
  void (*callback)(struct aviutl2_edit_section *edit);

  /**
   * Callback function when button is pressed (with object and setting item information)
   * The arguments have the same format as get_object_item_value()
   */
  void (*callback2)(struct aviutl2_edit_section *edit,
                   aviutl2_object_handle object,
                   wchar_t const *effect,
                   wchar_t const *item);
};

/**
 * String filter item (single line string)
 */
struct aviutl2_filter_item_string {
  /**
   * Setting type (L"string")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value pointer when filter function is called
   */
  wchar_t const *value;
};

/**
 * Text filter item (multi-line string)
 */
struct aviutl2_filter_item_text {
  /**
   * Setting type (L"text")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value pointer when filter function is called
   */
  wchar_t const *value;
};

/**
 * Folder selection filter item
 * Example: aviutl2_filter_item_folder folder = { L"folder", L"Folder", L"" };
 */
struct aviutl2_filter_item_folder {
  /**
   * Setting type (L"folder")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;

  /**
   * Setting value
   * Updated to current value pointer when filter function is called
   */
  wchar_t const *value;
};

/**
 * Separator filter item
 * Example: aviutl2_filter_item_separator separator = { L"separator", L"Center Coordinates" };
 */
struct aviutl2_filter_item_separator {
  /**
   * Setting type (L"separator")
   */
  wchar_t const *type;

  /**
   * Setting name
   */
  wchar_t const *name;
};

/**
 * Hidden condition filter item
 * Items that meet the hide condition can be hidden
 * Example: struct aviutl2_filter_item_hide_rule hide = { L"hiderule", L"File", L"Check", aviutl2_filter_item_hide_rule_operator_equal, 0 };
 */
enum aviutl2_filter_item_hide_rule_operator {
  aviutl2_filter_item_hide_rule_operator_equal = 0,     /**< == (Equal) */
  aviutl2_filter_item_hide_rule_operator_not_equal = 1, /**< != (Not equal) */
  aviutl2_filter_item_hide_rule_operator_greater = 2,   /**< > (Greater) */
  aviutl2_filter_item_hide_rule_operator_less = 3,      /**< < (Less) */
};

struct aviutl2_filter_item_hide_rule {
  /**
   * Setting type (L"hiderule")
   */
  wchar_t const *type;

  /**
   * Setting name to hide (items with setting values, settings groups, and separators)
   */
  wchar_t const *name;

  /**
   * Setting name of the hide condition
   * Check box items, list selection items, file selection items, and folder selection items
   * Per-section check box items return 2 when per-section is enabled (0/1/2)
   * File and folder selection items return whether they are selected (0/1)
   * Specify NULL to always hide
   * Specify "filter" to return whether it is a filter object (0/1)
   * Specify "input" to return the object input item type (0=not applicable/1=video/2=audio/3=video and audio)
   * Specify "output" to return the object output item type (0=not applicable/1=video/2=audio/3=video and audio)
   */
  wchar_t const *condition_name;

  /**
   * Comparison type for the hide condition
   */
  enum aviutl2_filter_item_hide_rule_operator const condition_operator;

  /**
   * Comparison value for the hide condition
   */
  int const condition_value;
};

//--------------------------------

/**
 * Vertex data structure (color)
 */
struct aviutl2_vertex_color {
  float x, y, z;    /**< Vertex coordinates */
  float r, g, b, a; /**< Vertex color (premultiplied alpha in the range 0.0 to 1.0) */
};

/**
 * Vertex data structure (color, normal)
 */
struct aviutl2_vertex_color_norm {
  float x, y, z;    /**< Vertex coordinates */
  float r, g, b, a; /**< Vertex color (premultiplied alpha in the range 0.0 to 1.0) */
  float vx, vy, vz; /**< Normal vector */
};

/**
 * Vertex data structure (texture)
 */
struct aviutl2_vertex_texture {
  float x, y, z; /**< Vertex coordinates */
  float u, v;    /**< Texture coordinates (normalized coordinates in the range 0.0 to 1.0) */
  float a;       /**< Vertex alpha value */
};

/**
 * Vertex data structure (texture, normal)
 */
struct aviutl2_vertex_texture_norm {
  float x, y, z;    /**< Vertex coordinates */
  float u, v;       /**< Texture coordinates (normalized coordinates in the range 0.0 to 1.0) */
  float a;          /**< Vertex alpha value */
  float vx, vy, vz; /**< Normal vector */
};

/**
 * Vertex list type
 */
enum aviutl2_vertex_type {
  aviutl2_vertex_type_triangle_color = 1,        /**< List of aviutl2_vertex_color triangles (vertex count must be a multiple of 3) */
  aviutl2_vertex_type_triangle_color_norm = 2,   /**< List of aviutl2_vertex_color_norm triangles (vertex count must be a multiple of 3) */
  aviutl2_vertex_type_triangle_texture = 3,      /**< List of aviutl2_vertex_texture triangles (vertex count must be a multiple of 3) */
  aviutl2_vertex_type_triangle_texture_norm = 4, /**< List of aviutl2_vertex_texture_norm triangles (vertex count must be a multiple of 3) */
  aviutl2_vertex_type_quad_color = 5,            /**< List of aviutl2_vertex_color quads (vertex count must be a multiple of 4) */
  aviutl2_vertex_type_quad_color_norm = 6,       /**< List of aviutl2_vertex_color_norm quads (vertex count must be a multiple of 4) */
  aviutl2_vertex_type_quad_texture = 7,          /**< List of aviutl2_vertex_texture quads (vertex count must be a multiple of 4) */
  aviutl2_vertex_type_quad_texture_norm = 8,     /**< List of aviutl2_vertex_texture_norm quads (vertex count must be a multiple of 4) */
};

/**
 * Sampler type
 */
enum aviutl2_sampler_mode {
  aviutl2_sampler_mode_clip = 0,   /**< Transparent color outside the region */
  aviutl2_sampler_mode_clamp = 1,  /**< Outermost color outside the region */
  aviutl2_sampler_mode_loop = 2,   /**< Loop outside the region */
  aviutl2_sampler_mode_mirror = 3, /**< Loop while mirroring the region outside the bounds */
  aviutl2_sampler_mode_dot = 4,    /**< No scaling interpolation (transparent color outside the region) */
};

/**
 * Output blend mode type (BlendState)
 */
enum aviutl2_blend_state_mode {
  aviutl2_blend_state_mode_copy = 0, /**< Copy output as-is */
  aviutl2_blend_state_mode_mask = 1, /**< Multiply alpha channel only (RGB values are not used) */
  aviutl2_blend_state_mode_draw = 2, /**< Alpha blend output */
  aviutl2_blend_state_mode_add = 3,  /**< Additive blend output */
};

/**
 * Camera control state type
 */
enum aviutl2_camera_mode {
  aviutl2_camera_mode_off = 0,      /**< Not subject to camera control */
  aviutl2_camera_mode_on = 1,       /**< Subject to camera control */
  aviutl2_camera_mode_edit_view = 2, /**< Subject to camera control (editing view) */
};

/**
 * Input image pixel format type
 */
enum aviutl2_input_pixel_format {
  aviutl2_input_pixel_format_rgba = 28, /**< DXGI_FORMAT_R8G8B8A8_UNORM (PIXEL_RGBA) */
  aviutl2_input_pixel_format_bgra = 87, /**< DXGI_FORMAT_B8G8R8A8_UNORM */
  aviutl2_input_pixel_format_bgr = 88,  /**< DXGI_FORMAT_B8G8R8X8_UNORM */
  aviutl2_input_pixel_format_pa64 = 11, /**< DXGI_FORMAT_R16G16B16A16_UNORM */
  aviutl2_input_pixel_format_hf64 = 10, /**< DXGI_FORMAT_R16G16B16A16_FLOAT */
  aviutl2_input_pixel_format_yuy2 = 107, /**< DXGI_FORMAT_YUY2 */
  aviutl2_input_pixel_format_yc48 = 13, /**< DXGI_FORMAT_R16G16B16A16_SNORM (compatibility) */
};

/**
 * Output image pixel format type
 */
enum aviutl2_output_pixel_format {
  aviutl2_output_pixel_format_rgba = 28, /**< DXGI_FORMAT_R8G8B8A8_UNORM (PIXEL_RGBA) */
  aviutl2_output_pixel_format_pa64 = 11, /**< DXGI_FORMAT_R16G16B16A16_UNORM */
  aviutl2_output_pixel_format_hf64 = 10, /**< DXGI_FORMAT_R16G16B16A16_FLOAT */
};

/**
 * Blend mode type
 */
enum aviutl2_blend_mode {
  aviutl2_blend_mode_none = 0,        /**< Normal */
  aviutl2_blend_mode_add = 1,         /**< Add */
  aviutl2_blend_mode_sub = 2,         /**< Subtract */
  aviutl2_blend_mode_mul = 3,         /**< Multiply */
  aviutl2_blend_mode_screen = 4,      /**< Screen */
  aviutl2_blend_mode_overlay = 5,     /**< Overlay */
  aviutl2_blend_mode_light = 6,       /**< Comparison (lighter) */
  aviutl2_blend_mode_dark = 7,        /**< Comparison (darker) */
  aviutl2_blend_mode_brightness = 8,  /**< Brightness */
  aviutl2_blend_mode_chroma = 9,      /**< Chroma */
  aviutl2_blend_mode_shadow = 10,     /**< Shadow */
  aviutl2_blend_mode_light_dark = 11, /**< Light and dark */
  aviutl2_blend_mode_diff = 12,       /**< Difference */
};

/**
 * Billboard type
 */
enum aviutl2_billboard_mode {
  aviutl2_billboard_mode_none = 0,      /**< Standard orientation (do nothing) */
  aviutl2_billboard_mode_side = 1,      /**< Face the camera only horizontally */
  aviutl2_billboard_mode_direction = 2, /**< Face the camera only vertically and horizontally */
  aviutl2_billboard_mode_camera = 3,    /**< Face the camera */
};

//--------------------------------

/**
 * Scene information
 */
struct aviutl2_scene_info {
  /**
   * Scene width, height
   */
  int width, height;

  /**
   * Scene frame rate
   */
  int rate, scale;

  /**
   * Scene sampling rate
   */
  int sample_rate;

  /**
   * Scene ID
   */
  int id;

  /**
   * ID of the scene from which rendering originated
   */
  int origin_id;

  /**
   * Flags
   */
  int flag;

  /**
   * ID for each scene rendering operation (image and audio use different ID sequences)
   */
  int64_t rendering_id;
};

enum {
  /**
   * Is this a rendering operation for a reference frame in a scene transition or motion blur?
   */
  aviutl2_scene_info_flag_reference_frame = 1,
};

/**
 * Check whether this is a rendering operation for a reference frame in a scene transition or motion blur
 * @param info Scene information
 * @return true if this is a rendering operation for a reference frame
 */
static inline bool aviutl2_scene_info_is_reference_frame(struct aviutl2_scene_info const *info) {
  return info->flag & aviutl2_scene_info_flag_reference_frame;
}

/**
 * Object information
 */
struct aviutl2_object_info {
  /**
   * Object ID (unique ID within the application)
   * Note: This is the unique ID of the drawing target object
   */
  int64_t id;

  /**
   * Current frame number of the object
   */
  int frame;

  /**
   * Total number of frames of the object
   */
  int frame_total;

  /**
   * Current time of the object (seconds)
   */
  double time;

  /**
   * Total time of the object (seconds)
   */
  double time_total;

  /**
   * Current image size of the object (for video filters)
   */
  int width, height;

  /**
   * Current audio sample position of the object (for audio filters)
   */
  int64_t sample_index;

  /**
   * Total number of audio samples of the object (for audio filters)
   */
  int64_t sample_total;

  /**
   * Current number of audio samples of the object (for audio filters)
   */
  int sample_num;

  /**
   * Number of audio channels of the object (for audio filters), typically 2
   */
  int channel_num;

  /**
   * Effect identifier inside the object (unique during application lifetime)
   */
  int64_t effect_id;

  /**
   * Flags
   */
  int flag;

  /**
   * Current layer number of the object
   * Note: This is the layer number of the drawing target object
   */
  int layer;

  /**
   * Current target index for multi-object processing
   * Note: For individual objects
   */
  int index;

  /**
   * Number of targets for multi-object processing (1 = single object / 0 = unknown)
   * Note: For individual objects
   */
  int num;

  /**
   * Start frame number of the object in global (scene) coordinates (0 based)
   */
  int frame_s;

  /**
   * End frame number of the object in global (scene) coordinates (0 based)
   */
  int frame_e;

  /**
   * Current layer number of the target effect
   * Note: This is the layer number of its own object
   */
  int effect_layer;

  /**
   * Rendering origin frame in global (scene) coordinates (integer starting at 0)
   */
  int origin_frame;

  /**
   * Handle of this object
   */
  aviutl2_object_handle handle;

  /**
   * Handle of this effect
   */
  aviutl2_effect_handle effect_handle;
};

enum {
  /**
   * Is filter object
   */
  aviutl2_object_info_flag_filter_object = 1,

  /**
   * Is a target of group control
   */
  aviutl2_object_info_flag_group_target = 2,

  /**
   * Is a target of camera control (video filters only)
   */
  aviutl2_object_info_flag_camera_target = 4,
};

/**
 * Check if object is a filter object
 * @param info Object information
 * @return true if filter object
 */
static inline bool aviutl2_object_info_is_filter_object(struct aviutl2_object_info const *info) {
  return info->flag & aviutl2_object_info_flag_filter_object;
}

/**
 * Check if object is a target of group control
 * @param info Object information
 * @return true if object is a target of group control
 */
static inline bool aviutl2_object_info_is_group_target(struct aviutl2_object_info const *info) {
  return info->flag & aviutl2_object_info_flag_group_target;
}

/**
 * Check if object is a target of camera control
 * @param info Object information
 * @return true if object is a target of camera control
 */
static inline bool aviutl2_object_info_is_camera_target(struct aviutl2_object_info const *info) {
  return info->flag & aviutl2_object_info_flag_camera_target;
}

/**
 * Object image parameter structure
 */
struct aviutl2_object_image_param {
  float x, y, z;    /**< Base coordinates */
  float rx, ry, rz; /**< Rotation angle (360.0 is one full rotation) */
  float sx, sy, sz; /**< Scale (1.0 = normal size) */
  float cx, cy, cz; /**< Center coordinates (relative to the base coordinates) */
  float alpha;      /**< Opacity (0.0 to 1.0 / 0.0 = transparent / 1.0 = opaque) */
};

/**
 * Object audio parameter structure
 */
struct aviutl2_object_audio_param {
  float vol_l, vol_r; /**< Volume multiplier (1.0 = normal) */
};

/**
 * Effect execution setting parameter structure
 */
struct aviutl2_effect_item_param {
  wchar_t const *name; /**< Setting name (setting key name in alias file) */
  char const *value;   /**< Setting value (UTF-8), same format as setting value in alias file */
};

/**
 * Camera control parameter structure
 */
struct aviutl2_camera_param {
  struct aviutl2_vector_xyz pos;      /**< Camera coordinates */
  struct aviutl2_vector_xyz target;   /**< Camera target coordinates */
  struct aviutl2_vector_xyz focus;    /**< Camera focus coordinates (used as the depth-of-field focus point) */
  struct aviutl2_vector_xyz up;       /**< Camera up direction unit vector */
  float angle;                        /**< Camera tilt */
  float distance;                     /**< Distance from the camera to the screen */
  float bokeh;                        /**< Camera depth blur strength */
};

//--------------------------------

/**
 * Anchor processing section structure
 * Can be used in the callback function for dragging an anchor point.
 * The data referenced by the value field of generic data items can be updated in the callback function.
 */
struct aviutl2_anchor_section {
  /** Index of the anchor specified in an aviutl2_anchor_handle function */
  int index;

  /** Coordinates of the anchor's destination when dragged */
  float x, y, z;

  /** Amount the anchor moved in the current drag operation */
  float dx, dy, dz;

  /** Coordinates where dragging the anchor began */
  float origin_x, origin_y, origin_z;

  /**
   * Parameter data passed to set_anchor_move_point_param()
   * The parameter data as it was when dragging began is set here.
   */
  void *param;

  /** User data pointer (set when FLAG_USERDATA is enabled), returned by func_create() */
  void *userdata;

  /** Edit section interface; read-only functions are available during anchor processing */
  struct aviutl2_edit_section *edit;

  /** Handle of the object itself */
  aviutl2_object_handle object;

  /** Handle of this object's effect */
  aviutl2_effect_handle effect;

  /**
   * Set the value of the specified track bar item
   * @param filter_item_track Pointer to the target FILTER_ITEM_TRACK
   * @param index Value index (corresponds to the index in TRACK_INFO::param)
   * @param value Value to set
   */
  void (*set_filter_item_track_value)(void *filter_item_track, int index, float value);
};

/**
 * Anchor flag constants
 */
enum {
  aviutl2_anchor_handle_flag_screen_position = 1, /**< Use screen coordinates */
  aviutl2_anchor_handle_flag_small_point = 2,      /**< Use a small anchor point (for draggable anchor points) */
  aviutl2_anchor_handle_flag_snap = 4,             /**< Snap anchors to coordinates set by set_anchor_target() when moved */
};

/**
 * Anchor operation handle structure
 * The default coordinate system for anchors is the object coordinate system.
 */
struct aviutl2_anchor_handle {
  /**
   * Deprecated in favor of the new functions.
   */
  void (*deprecated_set_anchor_move_point)(int index,
                                           float x,
                                           float y,
                                           float z,
                                           int flag,
                                           void *param,
                                           void (*func_proc_anchor)(struct aviutl2_anchor_section *anchor));

  /**
   * Deprecated in favor of the new functions.
   */
  void (*deprecated_set_anchor_line)(float x0,
                                     float y0,
                                     float z0,
                                     float x1,
                                     float y1,
                                     float z1,
                                     int flag,
                                     struct aviutl2_pixel_rgba color);

  /**
   * Set a draggable anchor point.
   * @param index Arbitrary anchor index, set in aviutl2_anchor_section
   * @param x,y,z Anchor coordinates in object coordinate space
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   * @param func_proc_anchor Callback for dragging the anchor
   */
  void (*set_anchor_move_point)(int index,
                                float x,
                                float y,
                                float z,
                                int flag,
                                void (*func_proc_anchor)(struct aviutl2_anchor_section *anchor));

  /**
   * Like set_anchor_move_point(), but also passes arbitrary parameter data (param, param_size).
   * The parameter data is copied into memory allocated by the anchor controller and set in aviutl2_anchor_section.
   * The parameter data as it was when dragging began is set in aviutl2_anchor_section.
   * @param param Pointer to arbitrary parameter data
   * @param param_size Size of arbitrary parameter data (if 0, the param pointer itself is set in aviutl2_anchor_section)
   */
  void (*set_anchor_move_point_param)(int index,
                                      float x,
                                      float y,
                                      float z,
                                      int flag,
                                      void *param,
                                      int param_size,
                                      void (*func_proc_anchor)(struct aviutl2_anchor_section *anchor));

  /**
   * Set an anchor line in the default color.
   * @param x0,y0,z0 Start coordinates of the anchor line
   * @param x1,y1,z1 End coordinates of the anchor line
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   */
  void (*set_anchor_line)(float x0,
                          float y0,
                          float z0,
                          float x1,
                          float y1,
                          float z1,
                          int flag);

  /**
   * Set a dashed anchor line in the specified color.
   * @param x0,y0,z0 Start coordinates of the anchor line
   * @param x1,y1,z1 End coordinates of the anchor line
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   * @param color Anchor line color
   */
  void (*set_anchor_line_color)(float x0,
                                float y0,
                                float z0,
                                float x1,
                                float y1,
                                float z1,
                                int flag,
                                struct aviutl2_pixel_rgba color);

  /**
   * Set an anchor point in the default color.
   * @param x,y,z Anchor coordinates
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   */
  void (*set_anchor_point)(float x, float y, float z, int flag);

  /**
   * Set a hollow anchor point in the specified color.
   * @param x,y,z Anchor coordinates
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   * @param color Anchor color
   */
  void (*set_anchor_point_color)(float x,
                                 float y,
                                 float z,
                                 int flag,
                                 struct aviutl2_pixel_rgba color);

  /**
   * Set coordinates for anchor snapping
   * @param pos_list Pointer to a list of target coordinates
   * @param pos_num Number of target coordinates
   * @param flag Anchor flags (aviutl2_anchor_handle_flag_*)
   */
  void (*set_anchor_target)(struct aviutl2_vector_xyz *pos_list, int pos_num, int flag);
};

//--------------------------------

/**
 * Video filter processing structure
 */
struct aviutl2_filter_proc_video {
  /**
   * Scene information
   */
  struct aviutl2_scene_info const *scene;

  /**
   * Object information
   */
  struct aviutl2_object_info const *object;

  /**
   * Get current object image data in PIXEL_RGBA format (from VRAM)
   * @param buffer Pointer to image data storage where the image data will be stored
   */
  void (*get_image_data)(struct aviutl2_pixel_rgba *buffer);

  /**
   * Set current object image data in PIXEL_RGBA format (write to VRAM)
   * @param buffer Pointer to image data to write to VRAM (if nullptr, image size is changed with uninitialized data)
   * @param width Image width
   * @param height Image height
   */
  void (*set_image_data)(struct aviutl2_pixel_rgba const *buffer, int width, int height);

  /**
   * Get pointer to current object's D3D image resource (ID3D11Texture2D)
   * @return Pointer to object's ID3D11Texture2D
   *         Valid until current image is changed (set_image_data) or filter processing ends
   */
  struct ID3D11Texture2D *(*get_image_texture2d)(void);

  /**
   * Get pointer to current framebuffer D3D image resource (ID3D11Texture2D)
   * @return Pointer to framebuffer ID3D11Texture2D
   *         Valid until filter processing ends
   */
  struct ID3D11Texture2D *(*get_framebuffer_texture2d)(void);

  /**
   * Edit section interface
   * Read-only functions are available during filter processing
   */
  struct aviutl2_edit_section *edit;

  /**
   * Current image parameter information of the object
   * Parameters can be modified directly
   * Note: These parameters are relative to the image output item parameters (same as script obj.ox and similar)
   */
  struct aviutl2_object_image_param *param;

  /**
   * Get image output item parameters of the specified object
   * @param object Target object handle (specify NULL to target the current object)
   *               Only objects in the scene targeted by current filter processing can be obtained
   * @param offset Time offset to retrieve in seconds (0 for current time)
   * @param param Pointer to parameter storage
   * @param param_size Size of parameter storage. Only that size is retrieved
   * @return false if the parameters cannot be obtained (for example, if a non-image object is specified)
   */
  bool (*get_output_image_param)(aviutl2_object_handle object,
                                 double offset,
                                 struct aviutl2_object_image_param *param,
                                 int param_size);

  /**
   * Get the image object on the specified layer
   * @param layer Target layer number
   * @param offset Time offset to retrieve in seconds (0 for current time)
   * @return Handle of the obtained object (returns NULL if it does not exist)
   */
  aviutl2_object_handle (*get_image_object)(int layer, double offset);

  /**
   * Draw the specified image resource to the framebuffer
   * @param resource Image resource name
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                 "tempbuffer" = virtual buffer
   *                 "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                 "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   * @param x Base X coordinate
   * @param y Base Y coordinate
   * @param z Base Z coordinate
   * @param rx Rotation angle around X (360.0 is one full rotation)
   * @param ry Rotation angle around Y (360.0 is one full rotation)
   * @param rz Rotation angle around Z (360.0 is one full rotation)
   * @param sx Scale on X (1.0 = normal size)
   * @param sy Scale on Y (1.0 = normal size)
   * @param sz Scale on Z (1.0 = normal size)
   * @param alpha Opacity (0.0 to 1.0 / 0.0 = transparent / 1.0 = opaque)
   * @return false on failure (for example, if the image resource name is invalid)
   */
  bool (*draw_image)(wchar_t const *resource,
                     float x,
                     float y,
                     float z,
                     float rx,
                     float ry,
                     float rz,
                     float sx,
                     float sy,
                     float sz,
                     float alpha);

  /**
   * Draw a polygon with the specified vertex list to the framebuffer
   * @param vertex_type Vertex list type
   * @param vertex_list Pointer to the vertex data list (pointer to a buffer of the specified vertex type)
   * @param vertex_num Number of vertices in the list
   * @param resource Texture image resource name (used only when textured)
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                 "tempbuffer" = virtual buffer
   *                 "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                 "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   * @return false on failure (for example, if the vertex count is invalid)
   */
  bool (*draw_poly)(enum aviutl2_vertex_type vertex_type, void const *vertex_list, int vertex_num, wchar_t const *resource);

  /**
   * Set the default anchor frame
   * Automatically set when func_proc_video() returns true
   * Use this when all object drawing is handled manually with draw_image() and related functions
   * @param width Object width (specify 0 to use a fixed-size anchor frame)
   * @param height Object height (specify 0 to use a fixed-size anchor frame)
   */
  void (*set_default_anchor)(int width, int height);

  /**
   * Set the blend mode for drawing
   * The blend mode for drawing to the framebuffer is applied only when the original blend mode is normal
   * Drawing becomes heavier when a blend mode is used
   * @param blend Blend mode
   */
  void (*set_blend_mode)(enum aviutl2_blend_mode blend);

  /**
   * Set the shininess for drawing
   * Used when the light source settings of camera control are enabled
   * @param shine Shininess (0.0 to 1.0)
   */
  void (*set_material_shine)(float shine);

  /**
   * Set the sampler for drawing
   * @param sampler Sampler type
   */
  void (*set_sampler_mode)(enum aviutl2_sampler_mode sampler);

  /**
   * Set whether back faces are hidden during drawing
   * @param culling true to hide back faces
   */
  void (*set_culling_state)(bool culling);

  /**
   * Set whether the object faces the camera during drawing
   * @param billboard Billboard type
   */
  void (*set_billboard_mode)(enum aviutl2_billboard_mode billboard);

  /**
   * Create an image resource (writes data to VRAM)
   * Image resources can be used for draw_image() and similar drawing
   * If an existing image resource name is specified, the resource is updated
   * @param resource Image resource name to create
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name). Released after filter processing
   *                 "tempbuffer" = virtual buffer (internally the same implementation as cache buffer)
   *                 "cache:xxxx" = cache buffer (xxxx is an arbitrary name). Shared with rendering process
   * @param buffer Pointer to image data (PIXEL_RGBA format). If NULL, the resource is created without initial data
   * @param width Image width
   * @param height Image height
   */
  void (*create_image_resource)(wchar_t const *resource, struct aviutl2_pixel_rgba const *buffer, int width, int height);

  /**
   * Get pointer to D3D image resource for the specified image resource (ID3D11Texture2D)
   * @param resource Image resource name
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                 "tempbuffer" = virtual buffer
   *                 "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                 "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   *                 "random" = random buffer (256x256 random values in range 0.0 to 1.0, DXGI_FORMAT_R32_FLOAT/r only)
   * @return Pointer to ID3D11Texture2D for the image resource (NULL if resource is not found)
   *         Valid until the image resource changes or filter processing ends
   */
  struct ID3D11Texture2D *(*get_image_resource_texture2d)(wchar_t const *resource);

  /**
   * Copy image resource
   * @param dst_resource Destination image resource name
   *                     If an existing image resource name is specified, the resource is updated
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name). Released after filter processing
   *                     "tempbuffer" = virtual buffer (internally the same implementation as cache buffer)
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name). Shared with rendering process
   * @param src_resource Source image resource name
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                     "framebuffer" = framebuffer
   *                     "tempbuffer" = virtual buffer
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                     "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   *                     "random" = random buffer (256x256 random values in range 0.0 to 1.0, DXGI_FORMAT_R32_FLOAT/r only)
   *                     "layer:xxxx[+]" = object on the layer (xxxx is the layer number; specifying "+" at the end executes additional filters)
   *                     "before" = immediately preceding object
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*copy_image_resource)(wchar_t const *dst_resource, wchar_t const *src_resource);

  /**
   * Clear image resource
   * @param resource Image resource name to clear
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                 "tempbuffer" = virtual buffer
   *                 "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   * @param color Clear color
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*clear_image_resource)(wchar_t const *resource, struct aviutl2_pixel_rgba color);

  /**
   * Draw specified image resource to destination image resource
   * @param dst_resource Destination image resource name
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                     "tempbuffer" = virtual buffer
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   * @param src_resource Source image resource name
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                     "tempbuffer" = virtual buffer
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                     "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   * @param x Base X coordinate
   * @param y Base Y coordinate
   * @param z Base Z coordinate
   * @param rx Rotation angle around X (360.0 is one full rotation)
   * @param ry Rotation angle around Y (360.0 is one full rotation)
   * @param rz Rotation angle around Z (360.0 is one full rotation)
   * @param sx Scale on X (1.0 = normal size)
   * @param sy Scale on Y (1.0 = normal size)
   * @param sz Scale on Z (1.0 = normal size)
   * @param alpha Opacity (0.0 to 1.0 / 0.0 = transparent / 1.0 = opaque)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*draw_image_to_resource)(wchar_t const *dst_resource,
                                 wchar_t const *src_resource,
                                 float x,
                                 float y,
                                 float z,
                                 float rx,
                                 float ry,
                                 float rz,
                                 float sx,
                                 float sy,
                                 float sz,
                                 float alpha);

  /**
   * Draw polygon with specified vertex list to destination image resource
   * @param dst_resource Destination image resource name
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                     "tempbuffer" = virtual buffer
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   * @param vertex_type Vertex list type
   * @param vertex_list Pointer to the vertex data list (pointer to a buffer of the specified vertex type)
   * @param vertex_num Number of vertices in the list
   * @param src_resource Texture image resource name (used only when textured)
   *                     "object" = current object (NULL also selects current object)
   *                     "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                     "tempbuffer" = virtual buffer
   *                     "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   *                     "image:xxxx" = image file (xxxx is an image file path). The image is cached in VRAM
   * @return false on failure (for example, if vertex count is invalid)
   */
  bool (*draw_poly_to_resource)(wchar_t const *dst_resource,
                                enum aviutl2_vertex_type vertex_type,
                                void const *vertex_list,
                                int vertex_num,
                                wchar_t const *src_resource);

  /**
   * Execute pixel shader
   * @param cso_file Compiled pixel shader binary file name (file name only)
   *                 Loaded from the same folder as the plugin and cached
   *                 Pixel Shader 5.0 compiled binaries are supported
   * @param target Output target image resource name
   *               Set as Direct3D render target
   *               "object" = current object (NULL also selects current object)
   *               "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *               "framebuffer" = framebuffer
   *               "tempbuffer" = virtual buffer
   *               "cache:xxxx" = cache buffer (xxxx is an arbitrary name)
   * @param resource_list Pointer to list of referenced image resource names (no binding when NULL)
   *                      Set to Direct3D shader resources (t0-)
   *                      Resource names that can be referenced:
   *                      "object", "resource:xxxx", "tempbuffer", "cache:xxxx", "image:xxxx", "random"
   *                      Cannot use the same resource as render target
   * @param resource_num Number of referenced image resources
   * @param constant Pointer to constant buffer data (no constant buffer when NULL)
   * @param constant_size Constant buffer size
   * @param blend_state Direct3D BlendState (NULL copies output as-is)
   * @param sampler_state Direct3D SamplerState(s0) (no sampler state when NULL)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*exec_pixelshader_file)(wchar_t const *cso_file,
                                wchar_t const *target,
                                wchar_t const **resource_list,
                                int resource_num,
                                void *constant,
                                int constant_size,
                                struct ID3D11BlendState *blend_state,
                                struct ID3D11SamplerState *sampler_state);

  /**
   * Execute compute shader
   * @param cso_file Compiled compute shader binary file name (file name only)
   *                 Loaded from the same folder as the plugin and cached
   *                 Compute Shader 5.0 compiled binaries are supported
   * @param target_list Pointer to list of read/write image resource names (Direct3D unordered access resources u0-)
   *                    Resource names that can be specified:
   *                    "object", "resource:xxxx", "framebuffer", "tempbuffer", "cache:xxxx"
   * @param target_num Number of read/write image resources
   * @param resource_list Pointer to list of referenced image resource names (no binding when NULL)
   *                      Set to Direct3D shader resources (t0-)
   *                      Resource names that can be referenced:
   *                      "object", "resource:xxxx", "tempbuffer", "cache:xxxx", "image:xxxx", "random"
   *                      Cannot use the same resource as unordered access target
   * @param resource_num Number of referenced image resources
   * @param constant Pointer to constant buffer data (no constant buffer when NULL)
   * @param constant_size Constant buffer size
   * @param count_x Thread group count on X axis
   * @param count_y Thread group count on Y axis
   * @param count_z Thread group count on Z axis
   * @param sampler_state Direct3D SamplerState(s0) (no sampler state when NULL)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*exec_computeshader_file)(wchar_t const *cso_file,
                                  wchar_t const **target_list,
                                  int target_num,
                                  wchar_t const **resource_list,
                                  int resource_num,
                                  void *constant,
                                  int constant_size,
                                  int count_x,
                                  int count_y,
                                  int count_z,
                                  struct ID3D11SamplerState *sampler_state);

  /**
   * Get predefined D3D output blend resource pointer (ID3D11BlendState)
   * @param blend Output blend mode type
   * @return Pointer to ID3D11BlendState (NULL if unsupported type)
   */
  struct ID3D11BlendState *(*get_blend_state)(enum aviutl2_blend_state_mode blend);

  /**
   * Get predefined D3D sampler resource pointer (ID3D11SamplerState)
   * @param sampler Sampler type
   * @return Pointer to ID3D11SamplerState (NULL if unsupported type)
   */
  struct ID3D11SamplerState *(*get_sampler_state)(enum aviutl2_sampler_mode sampler);

  /**
   * Execute pixel shader
   * @param data Pointer to compiled pixel shader data (for example, data embedded from a header file)
   * @param data_size Size of compiled pixel shader data
   * @param target Output target image resource name
   * @param resource_list Pointer to list of referenced image resource names (no binding when NULL)
   * @param resource_num Number of referenced image resources
   * @param constant Pointer to constant buffer data (no constant buffer when NULL)
   * @param constant_size Constant buffer size
   * @param blend_state Direct3D BlendState (NULL copies output as-is)
   * @param sampler_state Direct3D SamplerState(s0) (no sampler state when NULL)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*exec_pixelshader_data)(uint8_t const *data,
                                int data_size,
                                wchar_t const *target,
                                wchar_t const **resource_list,
                                int resource_num,
                                void *constant,
                                int constant_size,
                                struct ID3D11BlendState *blend_state,
                                struct ID3D11SamplerState *sampler_state);

  /**
   * Execute compute shader
   * @param data Pointer to compiled compute shader data (for example, data embedded from a header file)
   * @param data_size Size of compiled compute shader data
   * @param target_list Pointer to list of read/write image resource names (Direct3D unordered access resources u0-)
   * @param target_num Number of read/write image resources
   * @param resource_list Pointer to list of referenced image resource names (no binding when NULL)
   * @param resource_num Number of referenced image resources
   * @param constant Pointer to constant buffer data (no constant buffer when NULL)
   * @param constant_size Constant buffer size
   * @param count_x Thread group count on X axis
   * @param count_y Thread group count on Y axis
   * @param count_z Thread group count on Z axis
   * @param sampler_state Direct3D SamplerState(s0) (no sampler state when NULL)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*exec_computeshader_data)(uint8_t const *data,
                                  int data_size,
                                  wchar_t const **target_list,
                                  int target_num,
                                  wchar_t const **resource_list,
                                  int resource_num,
                                  void *constant,
                                  int constant_size,
                                  int count_x,
                                  int count_y,
                                  int count_z,
                                  struct ID3D11SamplerState *sampler_state);

  /**
   * Get the size of the specified image resource
   * @param resource Image resource name
   * @param width Pointer to storage for image width
   * @param height Pointer to storage for image height
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*get_image_resource_size)(wchar_t const *resource, int *width, int *height);

  /**
   * Get image data in the specified format from an image resource (from VRAM)
   * @param resource Image resource name
   * @param buffer Pointer to image data destination
   * @param width Destination image width
   * @param height Destination image height
   * @param pitch Number of bytes per row in destination image data
   * @param format Pixel format for output image data
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*get_image_resource_data)(wchar_t const *resource,
                                  void *buffer,
                                  int width,
                                  int height,
                                  int pitch,
                                  enum aviutl2_output_pixel_format format);

  /**
   * Set image data in the specified format to an image resource (write to VRAM)
   * If a non-existing image resource name is specified, a new resource is created
   * @param resource Image resource name to create/update
   * @param buffer Pointer to image data
   * @param width Image width
   * @param height Image height
   * @param pitch Number of bytes per row in image data
   * @param format Pixel format of input image data
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*set_image_resource_data)(wchar_t const *resource,
                                  void const *buffer,
                                  int width,
                                  int height,
                                  int pitch,
                                  enum aviutl2_input_pixel_format format);

  /**
   * Deprecated because this is redundant
   * Moved to aviutl2_edit_section
   */
  struct IDWriteFont *(*deprecated_get_font)(wchar_t const *font);

  /**
   * Change the data size of the specified generic data filter item
   * Changing the size updates the pointer to the generic data
   * @param filter_item_data Pointer to the target aviutl2_filter_item_data
   * @param size Size of the generic data
   */
  void (*set_filter_item_data_size)(void *filter_item_data, int size);

  /**
   * User data pointer (set when FLAG_USERDATA is enabled)
   * Pointer to user data returned by func_create()
   */
  void *userdata;

  /**
   * Release an image resource
   * @param resource Image resource name to release
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   * @return false on failure (for example, if an image resource name is invalid)
   */
  bool (*release_image_resource)(wchar_t const *resource);

  /**
   * Execute the specified effect
   * Filter effects and input item (such as Figure) effects can be executed
   * Specifying NULL for name, param_list, and resource executes filter effects from the current effect onward
   * @param name Effect name to execute (effect.name value in alias file)
   * @param param_list Pointer to the setting parameter list (no settings if NULL)
   * @param param_num Number of setting parameters
   * @param resource Image resource to process with the effect. A new resource is created when the effect is an input item
   *                 "object" = current object (NULL also selects current object)
   *                 "resource:xxxx" = standard resource (xxxx is an arbitrary name)
   *                 Even when targeting a standard resource, the current object's image parameters are referenced and updated
   * @return false on failure (for example, if the effect name or image resource name is invalid)
   */
  bool (*exec_effect)(wchar_t const *name,
                      struct aviutl2_effect_item_param *param_list,
                      int param_num,
                      wchar_t const *resource);

  /**
   * Set the blend mode for drawing
   * Unlike set_blend_mode(), the blend mode for drawing to the framebuffer is always applied
   * Drawing becomes heavier when a blend mode is used
   * @param blend Blend mode
   */
  void (*set_blend_mode_force)(enum aviutl2_blend_mode blend);

  /**
   * Get the group control object affecting the current object
   * @param index Index of the group control affecting the object in the upper direction
   *              (0 is the immediately preceding group control)
   * @return Handle of the obtained group control object (NULL if not affected by a group control)
   */
  aviutl2_object_handle (*get_group_control_object)(int index);

  /**
   * Get the coordinate transformation matrix applied to the current object by group controls
   * (the combined matrix of the group controls affecting the object)
   * @param matrix Pointer to matrix storage
   * @return false if the object is not affected by group controls
   */
  bool (*get_group_matrix)(struct aviutl2_xmmatrix *matrix);

  /**
   * Get the camera control state of the current object
   * @return Camera control state
   */
  enum aviutl2_camera_mode (*get_camera_mode)(void);

  /**
   * Get the camera control object affecting the current object
   * @return Handle of the obtained camera control object (NULL if not subject to camera control)
   */
  aviutl2_object_handle (*get_camera_control_object)(void);

  /**
   * Anchor operation handle
   * Set to NULL if anchors cannot be set
   */
  struct aviutl2_anchor_handle *anchor;

  /**
   * Draw the current object as individual objects
   * Must be called while incrementing the index for the number of individual objects to draw
   * The current object's image is discarded after this function executes
   * @param index Index of the individual object to draw
   * @param num Number of individual objects to draw
   * @param offset Base time offset (seconds) for the individual object to draw
   */
  void (*exec_multi_object)(int index, int num, double offset);

  /**
   * Get camera control parameters applied to the current object
   * @param param Pointer to parameter storage
   * @param param_size Size of parameter storage. Only that size is retrieved
   * @return false if the object is not subject to camera control
   */
  bool (*get_camera_param)(struct aviutl2_camera_param *param, int param_size);
};

/**
 * Audio filter processing structure
 */
struct aviutl2_filter_proc_audio {
  /**
   * Scene information
   */
  struct aviutl2_scene_info const *scene;

  /**
   * Object information
   */
  struct aviutl2_object_info const *object;

  /**
   * Get current object audio sample data
   * @param buffer Pointer to audio data storage where the audio data will be stored (audio data is PCM float 32-bit)
   * @param channel Audio channel number (0 = left/mono, 1 = right)
   */
  void (*get_sample_data)(float *buffer, int channel);

  /**
   * Set current object audio sample data
   * @param buffer Pointer to audio data to write (audio data is PCM float 32-bit)
   * @param channel Audio channel number (0 = left/mono, 1 = right)
   */
  void (*set_sample_data)(float const *buffer, int channel);

  /**
   * Edit section interface
   * Read-only functions are available during filter processing
   */
  struct aviutl2_edit_section *edit;

  /**
   * Current audio parameter information of the object
   * Parameters can be modified directly
   * Note: These parameters are relative to the audio output item parameters
   */
  struct aviutl2_object_audio_param *param;

  /**
   * Get audio output item parameters of the specified object
   * @param object Target object handle (specify NULL to target the current object)
   *               Only objects in the scene targeted by current filter processing can be obtained
   * @param offset Time offset to retrieve in seconds (0 for current time)
   * @param param Pointer to parameter storage
   * @param param_size Size of parameter storage. Only that size is retrieved
   * @return false if the parameters cannot be obtained (for example, if a non-audio object is specified)
   */
  bool (*get_output_audio_param)(aviutl2_object_handle object,
                                 double offset,
                                 struct aviutl2_object_audio_param *param,
                                 int param_size);

  /**
   * Get the audio object at the specified layer position
   * @param layer Target layer number
   * @param offset Time offset to retrieve in seconds (0 for current time)
   * @return Handle of the obtained object (returns NULL if it does not exist)
   */
  aviutl2_object_handle (*get_audio_object)(int layer, double offset);

  /**
   * Change the data size of the specified generic data filter item
   * Changing the size updates the pointer to the generic data
   * @param filter_item_data Pointer to the target aviutl2_filter_item_data
   * @param size Size of the generic data (16 KB or less)
   */
  void (*set_filter_item_data_size)(void *filter_item_data, int size);

  /**
   * User data pointer (set when FLAG_USERDATA is enabled)
   * Pointer to user data returned by func_create()
   */
  void *userdata;

  /**
   * Get data from the current audio buffer
   * @param buffer Pointer to storage for audio data (audio data is PCM float 32-bit)
   * @param channel Audio channel number (0 = left channel, 1 = right channel)
   */
  void (*get_audiobuffer_data)(float *buffer, int channel);

  /**
   * Set data in the current audio buffer
   * @param buffer Pointer to audio data (audio data is PCM float 32-bit)
   * @param channel Audio channel number (0 = left channel, 1 = right channel)
   */
  void (*set_audiobuffer_data)(float const *buffer, int channel);
};

//--------------------------------

/**
 * Filter plugin table
 */
struct aviutl2_filter_plugin_table {
  enum {
    /**
     * Support video filter
     */
    aviutl2_filter_plugin_table_flag_video = 1,

    /**
     * Support audio filter
     */
    aviutl2_filter_plugin_table_flag_audio = 2,

    /**
     * Support media object input (when making a media object)
     */
    aviutl2_filter_plugin_table_flag_input = 4,

    /**
     * Support filter object (when supporting filter objects)
     * For filter objects, image size cannot be changed
     */
    aviutl2_filter_plugin_table_flag_filter = 8,

    /**
     * Support user data
     * func_create() and func_destroy() are called
     */
    aviutl2_filter_plugin_table_flag_userdata = 16,

    /**
     * Do not display in the add menu list for objects and filter effects
     */
    aviutl2_filter_plugin_table_flag_hidemenu = 32,
  };

  /**
   * Flags
   */
  int flag;

  /**
   * Plugin name
   */
  wchar_t const *name;

  /**
   * Label display value (NULL for default label)
   */
  wchar_t const *label;

  /**
   * Plugin information
   */
  wchar_t const *information;

  /**
   * Configuration items (null-terminated array of pointers to aviutl2_filter_item_* structures)
   */
  void **items;

  /**
   * Video filter function pointer
   * Called only if FLAG_VIDEO is set
   * @param video Pointer to video filter processing parameters
   * @return Returning false aborts subsequent filter and output processing
   */
  bool (*func_proc_video)(struct aviutl2_filter_proc_video *video);

  /**
   * Audio filter function pointer
   * Called only if FLAG_AUDIO is set
   * @param audio Pointer to audio filter processing parameters
   * @return Returning false aborts subsequent filter and output processing
   */
  bool (*func_proc_audio)(struct aviutl2_filter_proc_audio *audio);

  /**
   * Function pointer called when an effect instance is created
   * Called only if FLAG_USERDATA is set
   * This is also called when the effect is not associated with an object
   * @param effect_id Effect ID (unique for each host application startup)
   * @return Pointer to arbitrary user data
   */
  void *(*func_create)(int64_t effect_id);

  /**
   * Function pointer called when an effect instance is destroyed
   * Called after all instances in edit data, Undo buffers, and similar data are destroyed
   * Called only if FLAG_USERDATA is set
   * This is also called when the effect is not associated with an object
   * @param effect_id Effect ID (unique for each host application startup)
   * @param userdata Pointer to user data returned by func_create()
   */
  void (*func_destroy)(int64_t effect_id, void *userdata);
};
