/**
 * @file sys_ops.c
 * @brief 系统信息查询实现：屏幕尺寸类型（读取 framebuffer sysfs）
 * @details 只读取 /sys/class/graphics/fb<N>/virtual_size，不打开 fb 设备节点、不依赖显示库；
 *          库内不打印日志，失败以负错误码返回（BASE_ERR_*，见 base_errno.h）。
 */
#include "sys_ops.h"
#include "base_errno.h"

#include <stdio.h>
#include <string.h>

/**
 * @brief 获取指定 framebuffer 的屏幕尺寸类型
 * @details 实现分四步：参数校验 → 拼 sysfs 路径 → 读取并清理缓冲 → 按内容匹配已知尺寸；
 *          匹配表与 SCREEN_SIZE_TYPE 枚举一一对应，新增尺寸需两处同步
 * @param fb_index framebuffer 序号，从 0 开始，不可为负
 * @return 非负值为屏幕尺寸类型；负值为错误码
 */
int sys_ops_screen_size(int fb_index)
{
    char tmpstr[64] = {0};
    if (fb_index<0)
        return -BASE_ERR_CHECKPARAM;
    // /sys/class/graphics/fb0/virtual_size
    snprintf(tmpstr, sizeof(tmpstr), "/sys/class/graphics/fb%d/virtual_size", fb_index);
    FILE* fp = fopen(tmpstr, "rb");
    if (NULL==fp)
        return -BASE_ERR_FILE_OPEN;
    // 清理缓存
    memset(tmpstr, 0, sizeof(tmpstr));
    fread(tmpstr, sizeof(tmpstr), 1, fp);
    fclose(fp);
    fp = NULL;

    // 判断类型
    if (0==strncmp(tmpstr, "480,480", strlen("480,480")))
        return SCREEN_SIZE_480X480;
    if (0==strncmp(tmpstr, "800,1280", strlen("800,1280")))
        return SCREEN_SIZE_800X1280;

    return -BASE_ERR_NOTFOUND;
}
