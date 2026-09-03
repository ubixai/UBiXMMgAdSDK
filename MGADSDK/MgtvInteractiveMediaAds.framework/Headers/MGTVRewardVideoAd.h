//
//  MGTVRewardVideoAd.h
//  MgtvInteractiveMediaAds
//
//  Created by Leo Fang on 2020/7/30.
//  Copyright © 2020 hunantv. All rights reserved.
//
// 激励视频

#import <Foundation/Foundation.h>


@class MGTVRewardVideoAd;

@protocol MGTVRewardVideoAdDelegate <NSObject>

@optional

/**
 广告数据加载成功回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdDidLoad:(MGTVRewardVideoAd *)rewardedVideoAd;

/**
 视频播放页即将展示回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdWillVisible:(MGTVRewardVideoAd *)rewardedVideoAd;

/**
 视频广告曝光回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdDidExposed:(MGTVRewardVideoAd *)rewardedVideoAd;

/**
 视频播放页关闭回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdDidClose:(MGTVRewardVideoAd *)rewardedVideoAd;

/**
 视频广告信息点击回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdDidClicked:(MGTVRewardVideoAd *)rewardedVideoAd;

/**
 视频广告各种错误信息回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 @param error 具体错误信息
 */
- (void)rewardVideoAd:(MGTVRewardVideoAd *)rewardedVideoAd didFailWithError:(NSError *)error;

/**
 视频广告视频播放完成达到激励条件回调

 @param rewardedVideoAd MGTVRewardVideoAd 实例
 */
- (void)rewardVideoAdDidPlayFinish:(MGTVRewardVideoAd *)rewardedVideoAd;

@end

@interface MGTVRewardVideoAd : NSObject

@property (nonatomic) BOOL videoMuted;

@property (nonatomic) BOOL hiddenCloseButtn;


/*
 *  委托对象
 */
@property (nonatomic, weak) id <MGTVRewardVideoAdDelegate> delegate;

/**
 构造方法

 @param appId - 媒体 ID
 @param placementId - 广告位 ID
 @return GDTRewardVideoAd 实例
 */
- (instancetype)initWithAppId:(NSString *)appId placementId:(NSString *)placementId;

/**
 加载广告方法
 @param viewController 用于 present 激励视频 VC
 viewControllerForPresentingModalView
 详解：[必选]开发者需传入用来弹出目标页的ViewController，一般为当前ViewController
 */
- (void)loadAdWithViewController:(UIViewController *)viewController;

/**
 *[必选]
 *展示激励视频广告
 */
- (void)render;

@end


