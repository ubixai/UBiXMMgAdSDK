//
//  MGTVVideoAd.h
//  MgtvInteractiveMediaAds
//
//  Created by Fang on 2018/12/17.
//  Copyright © 2018 hunantv. All rights reserved.
//
//  前贴片广告

#import <Foundation/Foundation.h>
#import <MgtvInteractiveMediaAds/MGTVWrapper.h>

/**
 *  视频广告播放器状态
 *
 *  播放器只可能处于以下状态中的一种
 *
 */
typedef NS_ENUM(NSUInteger, MGTVMediaPlayerStatus) {
    MGTVMediaPlayerStatusInitial = 0,         // 初始状态
    MGTVMediaPlayerStatusLoading = 1,         // 加载中
    MGTVMediaPlayerStatusStarted = 2,         // 开始播放
    MGTVMediaPlayerStatusPaused = 3,          // 用户行为导致暂停
    MGTVMediaPlayerStatusStoped = 4,          // 播放停止
    MGTVMediaPlayerStatusError = 5,           // 播放出错
};

/**
 *  广告容器横竖屏状态
 *
 */
typedef NS_ENUM(NSUInteger, MGTVMediaPlayerOrientation) {
    MGTVMediaPlayerOrientationPortrait = 0,         // 竖屏
    MGTVMediaPlayerOrientationLandscape = 1,         // 横屏
};

@class MGTVPreRollVideoAd;

@protocol MGTVPreRollVideoAdDelegate <NSObject>

/**
 * 拉取贴片广告成功
 */
- (void)preRollVideoAdSuccessToLoad:(MGTVPreRollVideoAd *)videoAd;

/**
 * 拉取贴片广告失败
 */
- (void)preRollVideoAdFailToLoad:(MGTVPreRollVideoAd *)videoAd error:(NSError *)error;

@optional
/**
 * 贴片广告曝光回调
 */
- (void)preRollVideoAdExposure:(MGTVPreRollVideoAd *)videoAd;

/**
 * 广告点击回调
 */
- (void)preRollVideoAdClicked:(MGTVPreRollVideoAd *)videoAd;

/**
 * 广告被关闭
 */
- (void)preRollVideoAdClosed:(MGTVPreRollVideoAd *)videoAd;

/**
 * 点击广告以后即将弹出全屏广告页
 */
- (void)preRollVideoAdWillPresentScreen:(MGTVPreRollVideoAd *)videoAd;

/**
 * 点击广告以后弹出全屏广告页
 */
- (void)preRollVideoAdDidPresentScreen:(MGTVPreRollVideoAd *)videoAd;

/**
 * 全屏广告页关闭
 */
- (void)preRollVideoAdDidDissmissScreen:(MGTVPreRollVideoAd *)videoAd;

/**
 * 广告点击之后应用进入后台时回调
 */
- (void)preRollVideoAdApplicationWillEnterBackground:(MGTVPreRollVideoAd *)videoAd;

/**
 * 视频广告 player 播放状态更新回调
 */
- (void)preRollVideoAd:(MGTVPreRollVideoAd *)videoAd playerStatusChanged:(MGTVMediaPlayerStatus)status;

/**
 * 广告剩余时间回调
 */
- (void)preRollVideoAdLifeTime:(NSUInteger)time;

@end

@interface MGTVPreRollVideoAd : NSObject

/**
 *  委托对象
 */
@property (nonatomic, weak) id<MGTVPreRollVideoAdDelegate> delegate;

/*
 *  viewControllerForPresentingModalView
 *  详解：[必选]开发者需传入用来弹出目标页的ViewController，一般为当前ViewController
 */
@property (nonatomic, weak) UIViewController *controller;

/**
 *  是否展示广告控制层，如果广告控制层自渲染设置为NO，默认为YES。
 *  自渲染需要额外申请权限，如无权限则设置无效。
 *  loadAd之前设置
 */
@property (nonatomic, assign) BOOL showControlView;

/**
 * 中途退出广告播放，切集或者退出播放页等场景
 */
- (void)contentComplete;

/**
 *  构造方法
 *  详解：appId - 媒体 ID
 *       placementId - 广告位 ID
 */
- (instancetype)initWithAppId:(NSString *)appId placementId:(NSString *)placementId;

/**
 * 加载广告
 * containerView展示贴片广告的容器
 */
- (void)loadAd:(UIView *)containerView;

/**
 *  广告点击调用方法,自渲染广告控制层的时候调用
 *  详解：当用户点击广告时，开发者需调用本方法，系统会弹出内嵌浏览器、或内置AppStore、
 *      或打开系统Safari，来展现广告目标页面
 *  @param location 点击坐标
 */
- (void)clickAd:(MGTVSDKClickedLocation)location;

/**
 * 同步横竖屏状态
 *
 * 在loadAd后调用
 */
- (void)syncStatusOfDeviceOrientation:(MGTVMediaPlayerOrientation)orientation;

/**
 * 恢复广告播放
 *
 */
- (void)resumeAdPlay;

/**
 * 暂停广告播放
 *
 */
- (void)pauseAdPlay;

/**
 * 广告播放时静音
 *
 */
- (void)videoMute:(BOOL)mute;

@end
