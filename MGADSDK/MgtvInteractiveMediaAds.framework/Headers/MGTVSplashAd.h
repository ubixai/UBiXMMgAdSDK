//
//  MGTVSplashAd.h
//  MgtvInteractiveMediaAds
//
//  Created by Fang on 2018/12/12.
//  Copyright © 2018 hunantv. All rights reserved.
//
// 开屏广告

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <MgtvInteractiveMediaAds/MgMiVideoSourceInfo.h>

@class MGTVSplashAd;

@protocol MGTVSplashAdDelegate <NSObject>

@optional
/**
*  加载广告数据成功
 1）对于客户端竞价可在此回调获取竞价价格；
 2）对于非客户端竞价的，可在此回调showInWindow
*/
- (void)splashAdLoadSuccess:(MGTVSplashAd *)splashAd;


/**
*  开屏广告素材拉取成功，建议在收到此回调后调用showInWindow方法
*/
- (void)splashAdDownLoadSucceed:(MGTVSplashAd *)splashAd;

/**
*  开屏广告成功展示
*/
- (void)splashAdSuccessPresentScreen:(MGTVSplashAd *)splashAd;

/**
 *  开屏广告错误回调,包括 加载失败，渲染失败等等
 */
- (void)splashAdFailToPresent:(MGTVSplashAd *)splashAd withError:(NSError *)error;

/**
 *  应用进入后台时回调
 *  详解: 当点击下载应用时会调用系统程序打开，应用切换到后台
 */
- (void)splashAdApplicationWillEnterBackground:(MGTVSplashAd *)splashAd;

/**
 *  开屏广告点击回调
 */
- (void)splashAdClicked:(MGTVSplashAd *)splashAd;

/**
 *  开屏广告关闭回调
 */
- (void)splashAdClosed:(MGTVSplashAd *)splashAd;

/**
 *  开屏广告点击将要弹出全屏广告页
 */
- (void)splashAdWillPresentFullScreenModal:(MGTVSplashAd *)splashAd;

/**
 *  开屏广告点击以后弹出全屏广告页
 */
- (void)splashAdDidPresentFullScreenModal:(MGTVSplashAd *)splashAd;

/**
 *  点击以后全屏广告页已经关闭
 */
- (void)splashAdDidDismissFullScreenModal:(MGTVSplashAd *)splashAd;

/**
 * 开屏广告剩余时间回调
 */
- (void)splashAdLifeTime:(NSUInteger)time;

@end

@interface MGTVSplashAd : NSObject

/**
 *  委托对象
 */
@property (nonatomic, weak) id<MGTVSplashAdDelegate> delegate;

/**
 *  拉取广告超时时间，默认为5秒
 *  详解：拉取广告超时时间，开发者调用loadAd方法以后会立即展示backgroundColor，然后在该超时时间内，如果广告拉
 *  取成功，则立马展示开屏广告，否则放弃此次广告展示机会。
 */
@property (nonatomic, assign) NSInteger fetchDelay;

/*
 *  viewControllerForPresentingModalView
 *  详解：[必选]开发者需传入用来弹出目标页的ViewController，一般为当前ViewController
 */
@property (nonatomic, weak) UIViewController *controller;

/*
 *  Bidding的价格,默认值为nil或@""
 */
@property (nonatomic, strong, readonly)NSString *biddingPrice;

/**
 *  构造方法
 *  详解：appId - 媒体 ID
 *       placementId - 广告位 ID
 */
- (instancetype)initWithAppId:(NSString *)appId placementId:(NSString *)placementId;

/**
 * 支持客户端竞价
 */
- (instancetype)initWithBiddingConfig:(MGBiddingConfig *)biddingConfig;

/**
 *  请求开机广告数据
 */
- (void)loadAdData;

/**
 *  广告发起请求并展示在Window中
 *  详解：[可选]发起拉取广告请求,并将获取的广告以全屏形式展示在传入的Window参数中
 *  提示: Splash广告只支持竖屏
 *  @param window 展示全屏开屏的容器
 *  @param biddingInfo [可选] 若是bidding必传参数!!!!!!!!
 *  biddingInfo入参key值说明：
 *  1、AUCTION_PRICE:竞胜价格，单位：分/cpm；
 *  2、HIGHEST_LOSS_PRICE:竞胜时其他参竞方的最高出价,单位：分/cpm；
 *  4、biddingInfo入参的value都传入字符串类型
 */
- (void)showInWindow:(UIWindow *)window biddingInfo:(NSDictionary *)biddingInfo;

/**
 *  广告发起请求并展示在Window中, 同时在屏幕底部设置应用自身的Logo页面或是自定义View
 *  详解：[可选]发起拉取广告请求,并将获取的广告以半屏形式展示在传入的Window的上半部，剩余部分展示传入的bottomView
 *       请注意1.bottomView需设置好宽高，所占的空间不能过大，并保证高度不超过屏幕高度的 25%。2.Splash广告只支持竖屏
 *  @param window 展示开屏的容器
 *  @param bottomView 自定义底部View，可以在此View中设置应用Logo
 *  @param biddingInfo [可选] 若是bidding必传参数!!!!!!!!
 *  biddingInfo入参key值说明：
 *  1、AUCTION_PRICE:竞胜价格，单位：分/cpm；
 *  2、HIGHEST_LOSS_PRICE:竞胜时其他参竞方的最高出价,单位：分/cpm；
 *  4、biddingInfo入参的value都传入字符串类型
 */
- (void)showInWindow:(UIWindow *)window withBottomView:(UIView *)bottomView biddingInfo:(NSDictionary *)biddingInfo;

/**
 *  广告发起请求并展示在Window中, 同时在屏幕底部设置应用自身的Logo页面或是自定义View,skipView是自定义的“跳过”样式
 *  详解：[可选]发起拉取广告请求,并将获取的广告以半屏形式展示在传入的Window的上半部，剩余部分展示传入的bottomView
 *       请注意1.bottomView需设置好宽高，所占的空间不能过大，并保证高度不超过屏幕高度的 25%。2.Splash广告只支持竖屏
 *  skipView
 *  @param window 展示开屏的容器
 *  @param bottomView 自定义底部View，可以在此View中设置应用Logo
 *  @param skipView 自定义”跳过“View.
 *  @param biddingInfo [可选] 若是bidding必传参数!!!!!!!!
 *  biddingInfo入参key值说明：
 *  1、AUCTION_PRICE:竞胜价格，单位：分/cpm；
 *  2、HIGHEST_LOSS_PRICE:竞胜时其他参竞方的最高出价,单位：分/cpm；
 *  4、biddingInfo入参的value都传入字符串类型
 */
- (void)showInWindow:(UIWindow *)window withBottomView:(UIView *)bottomView skipView:(UIView *)skipView biddingInfo:(NSDictionary *)biddingInfo;

/**
 *  竞价失败
 *  详解：[接入的是竞价模式必选]竞价失败后需要调用此方法将失败相关信息传入
 *  info入参key值说明：
 *  1、AUCTION_PRICE:竞胜方价格，单位：分/cpm；
 *  2、AUCTION_SEAT_ID:竞胜方来源包含两个值【“1” 输给第三方ADN；“2” 输给自售广告主】；
 *  3、AUCTION_LOSS：包含如下值【“1” 有广告回包竞败； “2”  无广告回包（无填充、超时等原因）； “101”  有广告回包，但没有参与竞价（无比价机会）； “10001”  其他】
 *  4、info入参的value都传入字符串类型
 */
- (void)biddingFailure:(NSDictionary *)info;



///释放广告请求资源,用于广告对象销毁等操作
- (void)destroy;

@end

