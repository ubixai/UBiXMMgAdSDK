//
//  MGTVNativeExpressAd.h
//  MgtvInteractiveMediaAds
//
//  Created by Fang on 2018/12/19.
//  Copyright © 2018 hunantv. All rights reserved.
//
//  通栏模板

#import <Foundation/Foundation.h>
#import <MgtvInteractiveMediaAds/MGTVWrapper.h>
#import <MgtvInteractiveMediaAds/MgMiVideoSourceInfo.h>


@class MGTVNativeExpressAd;
@class MGTVNativeExpressAdView;
@class MgMiVideoSourceInfo;


@protocol MGTVNativeExpressAdDelegate <NSObject>

@optional
/**
 * 拉取原生模板广告成功
 */
- (void)nativeExpressAdSuccessToLoad:(MGTVNativeExpressAd *)nativeExpressAd views:(NSArray<__kindof MGTVNativeExpressAdView *> *)views;

/**
 * 拉取原生模板广告失败
 */
- (void)nativeExpressAdFailToLoad:(MGTVNativeExpressAd *)nativeExpressAd error:(NSError *)error;

/**
 * 原生模板广告渲染成功, 此时的 nativeExpressAdView.size.height 根据 size.width 完成了动态更新。
 */
- (void)nativeExpressAdViewRenderSuccess:(UIView *)nativeExpressAdView;

/**
 * 原生模板广告渲染失败
 */
- (void)nativeExpressAdViewRenderFail:(UIView *)nativeExpressAdView;

/**
 * 原生模板广告曝光回调
 */
- (void)nativeExpressAdViewExposure:(MGTVNativeExpressAdView *)nativeExpressAdView;

/**
 * 原生模板广告点击回调
 */
- (void)nativeExpressAdViewClicked;

/**
 * 原生模板广告被关闭
 */
- (void)nativeExpressAdViewClosed;

/**
 * 点击原生模板广告以后即将弹出全屏广告页
 */
- (void)nativeExpressAdViewWillPresentScreen;

/**
 * 点击原生模板广告以后弹出全屏广告页
 */
- (void)nativeExpressAdViewDidPresentScreen;

/**
 * 全屏广告页将要关闭
 */
- (void)nativeExpressAdViewDidDissmissScreen;

/**
 * 原生模板广告点击之后应用进入后台时回调
 */
- (void)nativeExpressAdViewApplicationWillEnterBackground;

/**
 * 原生模板广告触发动作回调
 */

- (void)nativeExpressAd:(MGTVNativeExpressAd *)nativeExpressAd actionType:(MGTVAdButtonAction)type parameter:(id)parameter;

@end

@interface MGTVNativeExpressAd : NSObject
/**
 *  委托对象
 */
@property (nonatomic, weak) id<MGTVNativeExpressAdDelegate> delegate;

/**
 *  infoExtension
 *  详解[非必选]：开发者需传入当前播放的视频信息
 *  loadAd之前设置
 */
@property (nonatomic, strong) MgMiVideoSourceInfo *infoExtension;

/**
 *  构造方法
 *  详解：appId - 媒体 ID
 *       placementId - 广告位 ID
 *       nid - 内容位id [可选]
 *       adSize - 广告展示的宽高
 */
- (instancetype)initWithAppId:(NSString *)appId placementId:(NSString *)placementId adSize:(CGSize)size nid:(NSString *)nid;

/**
 *  构造方法：如需要接入竞价模式请使用此初始化方法！！！
 *  详解：参照biddingConfig类说明
 */
- (instancetype)initWithBiddingConfig:(MGBiddingConfig *)biddingConfig;

/**
 *  广告发起请求方法
 *  详解：[必选]发起拉取广告请求,在获得广告数据后回调delegate；
 *  如果接入的是竞价模式，在获得广告数据后回调竞价价格，详见代理:- (void)nativeExpressAd:(MGTVNativeExpressAd *)nativeExpressAd actionType:(MGTVAdButtonAction)type parameter:(id)parameter
 *  @param adCount 一次拉取广告的个数
 */
- (void)loadAd:(NSInteger)adCount;

/**
 *  展示广告
 *  详解：[接入的是竞价模式必选]竞价成功后需要调用此方法才将会回调广告视图
 *  info入参key值说明：
 *  1、AUCTION_PRICE:竞胜价格，单位：分/cpm；
 *  2、HIGHEST_LOSS_PRICE:竞胜时其他参竞方的最高出价,单位：分/cpm；
 *  4、info入参的value都传入字符串类型
 *
 */
- (void)showAdWithBiddingInfo:(NSDictionary *)info;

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

/**
 *  广告显示周期
 *  详解：[非必选]在广告出现，消失时的方法
 *  @param type 参照MGMIADActionType传值
 */
- (void)doNativeExpressAd:(MGTVAdButtonAction)type parameter:(id)parameter;

/*
 *  viewControllerForPresentingModalView
 *  详解：[必选]开发者需传入用来弹出目标页的ViewController，一般为当前ViewController
 */
@property (nonatomic, weak) UIViewController *controller;

/*
 *  详解：[非必选]开发者在适合的时机调用
 */
- (void)resumeNativeExpressAd;


/*
 *  详解：[非必选]获取当前广告素材类型，开发者在适合的时机调用
 */
- (MGTVCreativeType)getNativeExpressAdCreativeType;


/*
*  详解：[非必选]接入广告的来源，开发者在适合的时机调用
*/
@property(nonatomic,assign)MGTVFrom from;


/*
*  详解：[非必选]屏幕方向 在改变方向时需要重新设置该值,默认竖屏-UIInterfaceOrientationPortrait
*/
@property(nonatomic,assign)UIInterfaceOrientation orientation;


/*
*  详解：[必选]释放广告资源,页面销毁时调用
*/
- (void)destroyAD;

@end
