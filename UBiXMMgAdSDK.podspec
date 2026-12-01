Pod::Spec.new do |s|
  s.name         = 'UBiXMMgAdSDK'
  s.version      = '3.6.6.20261126.0'
  s.summary      = '芒果广告联盟 iOS SDK (MgtvInteractiveMediaAds) 二进制壳包，由 UBiX 维护分发'
  s.description  = <<-DESC
    芒果广告联盟
  DESC

  s.homepage     = 'https://www.ubixai.com/product/md'
  s.author       = { 'UBiX' => 'sdk@ubixai.com' }
  s.source       = { :git => 'https://github.com/ubixai/UBiXMMgAdSDK.git', :tag => s.version.to_s }
  s.license      = { :type => 'Commercial', :text => 'Copyright © hunantv. 芒果广告联盟 SDK，版权归芒果官方所有，本仓仅做分发包装。' }

  s.platform     = :ios, '13.0'
  s.swift_version = '4.2'

  s.static_framework = true

  s.vendored_frameworks = 'MGADSDK/MgtvInteractiveMediaAds.framework'
  s.resources           = ['MGADSDK/ImgotvInteractiveMediaAds.bundle']

  s.frameworks = %w[
    Accelerate AdSupport AppTrackingTransparency AudioToolbox AVFoundation
    CoreGraphics CoreHaptics CoreImage CoreLocation CoreMedia CoreML
    CoreMotion CoreTelephony CoreText Foundation ImageIO JavaScriptCore
    MapKit MediaPlayer MobileCoreServices QuartzCore Security
    SystemConfiguration UIKit WebKit
  ]
  s.libraries = %w[z xml2 bz2 c++ c++abi iconv resolv.9 sqlite3]

  s.pod_target_xcconfig = {
    'OTHER_LDFLAGS' => '$(inherited) -ObjC',
  }
  s.user_target_xcconfig = {
    'OTHER_LDFLAGS' => '$(inherited) -ObjC'
  }
end
