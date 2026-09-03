//
//  MGTVNatvieAd.h
//  MgtvInteractiveMediaAds
//
//  Created by Fang on 2018/12/12.
//  Copyright © 2018 hunantv. All rights reserved.
//
// 自渲染通栏广告

#import <Foundation/Foundation.h>
#import <MgtvInteractiveMediaAds/MGTVWrapper.h>
#import <MgtvInteractiveMediaAds/MgMiVideoSourceInfo.h>




extern NSString* const MGTVNativeAdDataKeyTitle;
extern NSString* const MGTVNativeAdDataKeyDesc;
extern NSString* const MGTVNativeAdDataKeyImgUrl;

@interface MGTVNativeAdData : NSObject

/*
 *  广告内容字典
 *  详解：[必选]开发者调用LoadAd成功之后从该属性中获取广告数据
 *       广告数据以字典的形式存储，开发者目前可以通过如下键获取数据
 *          1. MGTVNativeAdDataKeyTitle      标题
 *          2. MGTVNativeAdDataKeyDesc       描述
 *          3. MGTVNativeAdDataKeyImgUrl     大图Url
 */
@property (nonatomic, retain, readonly) NSDictionary *properties;

/*
 *  判断两个原生广告数据对象是否相等
 */
- (BOOL)equalsAdData:(MGTVNativeAdData *)data;

@end

@class MGTVNatvieAd;

@protocol MGTVNatvieAdDelegate <NSObject>

/**
 *  原生广告加载广告数据成功回调，返回为MGTVNativeAdData对象的数组
 */
- (void)nativeAdSuccessToLoad:(NSArray *)nativeAdDataArray;

/**
 *  原生广告加载广告数据失败回调
 */
- (void)nativeAdFailToLoad:(NSError *)error;

@optional
/**
 *  原生广告点击之后将要展示内嵌浏览器或应用内AppStore回调
 */
- (void)nativeAdWillPresentScreen;

/**
 *  原生广告点击之后应用进入后台时回调
 */
- (void)nativeAdApplicationWillEnterBackground;

/**
 * 原生广告点击以后，内置AppStore或是内置浏览器被关闭时回调
 */
- (void)nativeAdClosed;

/**
 * 原生模板广告动作回调，如接入的是竞价模式则会回调芒果方价格
 */

- (void)nativeAd:(MGTVNatvieAd *)nativeAd actionType:(MGTVAdButtonAction)type parameter:(id)parameter;

@end

@interface MGTVNatvieAd : NSObject

/*
 *  viewControllerForPresentingModalView
 *  详解：[必选]开发者需传入用来弹出目标页的ViewController，一般为当前ViewController
 */
@property (nonatomic, weak) UIViewController *controller;

/**
 *  委托对象
 */
@property (nonatomic, weak) id<MGTVNatvieAdDelegate> delegate;

/**
 *  构造方法
 *  详解：appId - 媒体 ID
 *       placementId - 广告位 ID
 */
- (instancetype)initWithAppId:(NSString *)appId placementId:(NSString *)placementId;


/**
 *  构造方法：如需要接入竞价模式请使用此初始化方法！！！
 *  详解：参照biddingConfig类说明
 */
- (instancetype)initWithBiddingConfig:(MGBiddingConfig *)biddingConfig;


/**
 *  广告发起请求方法
 *  详解：[必选]发起拉取广告物料请求,在获得广告数据后回调delegate；
 *  如果接入的是竞价模式，在获得广告数据后只回调竞价价格，详见代理:- (void)nativeAd:(MGTVNativeAd *)nativeAd actionType:(MGTVAdButtonAction)type parameter:(id)parameter
 *  如接入的是普通模式则回调广告物料，详见代理：- (void)nativeAdSuccessToLoad:(NSArray *)nativeAdDataArray
 *  @param adCount 一次拉取广告的个数
 */
- (void)loadAd:(int)adCount;


/**
 *  竞价模式竞胜
 *  详解：[接入的是竞价模式必选]竞价成功后需要调用此方法才将会回调广告物料
 *  info入参key值说明：
 *  1、AUCTION_PRICE:竞胜价格，单位：分/cpm；
 *  2、HIGHEST_LOSS_PRICE:竞胜时其他参竞方的最高出价,单位：分/cpm；
 *  4、info入参的value都传入字符串类型
 */
- (void)natvieAdWinWithBiddingInfo:(NSDictionary *)info;


/**
 *  竞价模式竞败
 *  详解：[接入的是竞价模式必选]竞价失败后需要调用此方法将失败相关信息传入
 *  info入参key值说明：
 *  1、AUCTION_PRICE:竞胜方价格，单位：分/cpm；
 *  2、AUCTION_SEAT_ID:竞胜方来源包含两个值【“1” 输给第三方ADN；“2” 输给自售广告主】；
 *  3、AUCTION_LOSS：包含如下值【“1” 有广告回包竞败； “2”  无广告回包（无填充、超时等原因）； “101”  有广告回包，但没有参与竞价（无比价机会）； “10001”  其他】
 *  4、info入参的value都传入字符串类型
 */
- (void)natvieAdFailureWithBiddingInfo:(NSDictionary *)info;

/**
 *  广告数据渲染完毕即将展示时调用方法
 *  详解：[必选]广告数据渲染完毕，即将展示时需调用本方法。
 *      @param nativeAdData 广告渲染的数据对象
 *      @param view         渲染出的广告结果页面
 */
- (void)attachAd:(MGTVNativeAdData *)nativeAdData toView:(UIView *)view;

/**
 *  广告点击调用方法
 *  详解：当用户点击广告时，开发者需调用本方法，系统会弹出内嵌浏览器、或内置AppStore、
 *      或打开系统Safari，来展现广告目标页面
 *      @param nativeAdData 用户点击的广告数据对象
*       @param location 点击坐标
 */
- (void)clickAd:(MGTVNativeAdData *)nativeAdData clickLocation:(MGTVSDKClickedLocation)location;

@end
