//
//  MGTVSDKConfig.h
//  MgtvInteractiveMediaAds
//
//  Created by Fang on 2018/12/12.
//  Copyright © 2018 hunantv. All rights reserved.
//
// 芒果TV SDK 通用配置项

#import <Foundation/Foundation.h>



/**
 SDK初始化配置类
 */
@interface MGADSettings : NSObject

/**
 【可选】adIcf-允许展现个性化推荐广告，“1”：允许  其他值：不允许；默认允许
 */
@property(nonatomic,copy) NSString *adIcf;

/**
 【可选】是否允许使用位置信息。“1”：允许  其他值：不允许；默认允许
 */
@property (nonatomic, copy) NSString *canUseLocation;

/**
【可选】是否允许使用IDFA。“1”：允许  其他值：不允许；默认允许
*/
@property (nonatomic, copy) NSString *canUseDeviceIDFA;

/**
【可选】是否允许使用传感器。“1”：允许  其他值：不允许；默认允许
*/
@property (nonatomic, copy)NSString *canUseSensor;

/**
【可选】当canUseLocation不允许获取时，可设置自定义的值
*/
@property (nonatomic, assign) double customLatitude;  // 纬度
@property (nonatomic, assign) double customLongitude; // 经度

/**
【可选】当canUseDeviceIDFA不允许获取时，可设置自定义的值
*/
@property (nonatomic, copy) NSString *customIDFA;     // idfa

/**
 【可选】language-设置当前语言   默认：简体中文
 0-简体中文
 6-马来西亚
 10-英文
 18-印度尼西亚
 19-越南
 23-泰国
 其他非负-繁体中文
 */
@property(nonatomic,assign) NSInteger language;

@property(nonatomic,assign)BOOL isAboard;//是否是国际版

@end


@interface MGTVSDKConfig : NSObject

/**
 * 获取 SDK 版本
 */
+ (NSString *)sdkVersion;

/**
 * 获取SDK配置项，在didFinishLaunchingWithOptions中调用
 *  详解：appId - 媒体 ID
 *  settings - SDK相关配置项
 */
+ (void)updateConfig:(NSString *)appID settings:(MGADSettings *)settings;


/**
 * 获取SDK配置项，在didFinishLaunchingWithOptions中调用
 *  详解：appId - 媒体 ID
 *  settings - SDK相关配置项
 *  completeHandler - 初始化完成后的结果：error为nil表示成功，error有值表示失败
 */
+ (void)updateConfig:(NSString *)appID settings:(MGADSettings *)settings completeHandler:(void (^)(NSError *error))completeHandler;



/**
 *  详解：清除广告SDK本地缓存的配置
 */
+ (void)clearADSDKConfig;


@end

