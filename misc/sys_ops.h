/**
 * @file sys_ops.h
 * @brief 系统信息查询（基础库）：按 framebuffer 设备读取屏幕尺寸类型
 * @details 依据 /sys/class/graphics/fb<N>/virtual_size 的内容判定屏幕尺寸；
 *          本层只提供能力、不做业务决策，库内不打印日志，
 *          失败一律返回负错误码（BASE_ERR_*，定义见 base_errno.h）。
 */
#ifndef __SYS_OPS_H__
#define __SYS_OPS_H__
#ifdef __cplusplus
extern "C" {
#endif

/* ===== 类型定义 ===== */

/**
 * 屏幕尺寸类型
 * 单位/范围：枚举值，与 framebuffer virtual_size 的已知取值一一对应
 * 默认值依据：枚举从 0 开始，0 同时是「480x480」的取值，
 *             故调用方不能用 0 判成功，须以「返回值 < 0」判失败
 */
typedef enum {
    SCREEN_SIZE_480X480 = 0, /**< 480x480（virtual_size 内容为 "480,480"） */
    SCREEN_SIZE_800X1280     /**< 800x1280（virtual_size 内容为 "800,1280"） */
} SCREEN_SIZE_TYPE;

/* ===== 函数声明（集中放在末尾） ===== */

/**
 * @brief 获取指定 framebuffer 的屏幕尺寸类型
 * @details 读取 /sys/class/graphics/fb<fb_index>/virtual_size，按内容匹配已知尺寸；
 *          内容形如 "480,480"，未命中已知列表时返回 -BASE_ERR_NOTFOUND
 * @param fb_index framebuffer 序号，从 0 开始，不可为负
 * @return 非负值为屏幕尺寸类型（SCREEN_SIZE_TYPE，其中 0 表示 480x480）；
 *         负值为错误码：-BASE_ERR_CHECKPARAM 入参非法、
 *         -BASE_ERR_FILE_OPEN 设备属性文件打开失败、
 *         -BASE_ERR_NOTFOUND 尺寸不在已知列表内
 * @note 判定成功与否请用「返回值 < 0」，不要用 0 判断
 */
int sys_ops_screen_size(int fb_index);

#ifdef __cplusplus
}
#endif
#endif /* __SYS_OPS_H__ */
