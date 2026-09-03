//
//  MGTVWrapper.h
//  MGTV
//
//  Created by youjian on 2022/1/21.
//  Copyright © 2022 hunantv. All rights reserved.
//

#import <Foundation/Foundation.h>

#ifndef MGTVWrapper_h
#define MGTVWrapper_h

NS_ASSUME_NONNULL_BEGIN


typedef NS_ENUM(NSUInteger, MGTVBiddingType) {
    MGTVBiddingTypeUnkown,
    MGTVBiddingTypeAPP,//客户端竞价模式
    
};

typedef NS_ENUM(NSUInteger, MGTVAdButtonAction) {
    MGTVAdButtonActionUnkown,
    MGTVAdButtonActionBack,
    MGTVAdButtonActionSkipByVip,//点击倒计时
    MGTVAdButtonActionSmall,//切换到小屏，竖屏
    MGTVAdButtonActionLarge,//切换到大屏，横屏
    MGTVAdButtonActionMute,//广告静音
    MGTVAdButtonActionUnmute,//广告恢复声音
    
    MGTVAdButtonActionFeedBannerADWillShow,//大芒广告将要展示
    MGTVAdButtonActionFeedBannerADPause,//大芒广告暂停
    MGTVAdButtonActionFeedBannerADResume,//大芒广告恢复
    MGTVAdButtonActionFeedBannerADDidFinish,//大芒广告播放完毕
    MGTVAdButtonActionFeedBannerADDidDismiss,//大芒广告被滑走
    MGTVAdButtonActionBiddingInfo,//回调竞价信息给接入方
};

// 接入广告的模块
typedef NS_ENUM(NSUInteger, MGTVFrom) {
    MGTVFromVod,//单视频
    MGTVFromFeed,//卡片式feed
    MGTVFromImmer,//沉浸式feed
    MGTVFromVideoDetail,//播放详情页
    MGTVFromDlna,//投屏
    MGTVFromLive,//直播
};

// 广告类型
typedef NS_ENUM(NSUInteger, MGTVCreativeType) {
    MGTVCreativeTypeUnkown,//未知类型
    MGTVCreativeTypeImage,//图片
    MGTVCreativeTypeVideo,//视频
    MGTVCreativeTypeH5Video,//zip包视频
};
//广告点击信息
struct MGTVSDKClickedLocation {
    CGPoint resPoint;       //相对素材坐标
    CGPoint screenPoint;    //相对屏幕坐标
};
typedef struct CG_BOXABLE MGTVSDKClickedLocation MGTVSDKClickedLocation;

#define kAUCTION_PRICE @"AUCTION_PRICE"
#define kHIGHEST_LOSS_PRICE @"HIGHEST_LOSS_PRICE"
#define kAUCTION_SEAT_ID @"AUCTION_SEAT_ID"
#define kAUCTION_LOSS @"AUCTION_LOSS"


NS_ASSUME_NONNULL_END

#endif /* MGTVWrapper.h */
