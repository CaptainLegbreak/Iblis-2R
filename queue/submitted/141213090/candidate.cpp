// The Debug build's source for this function (Iblis-2R-Debug 0x144E9AD50) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "bgs/low/pb/client/channel_types.pb.h"
#include <algorithm>
#include "google/protobuf/stubs/common.h"
#include "google/protobuf/stubs/once.h"
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/channel_types.ltcg.h"
#define INTERNAL_SUPPRESS_PROTOBUF_FIELD_DEPRECATION
#define IBLIS_PLAIN

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {

namespace {

const ::google::protobuf::Descriptor* Message_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  Message_reflection_ = NULL;
const ::google::protobuf::Descriptor* ListChannelsOptions_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  ListChannelsOptions_reflection_ = NULL;
const ::google::protobuf::Descriptor* ChannelDescription_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  ChannelDescription_reflection_ = NULL;
const ::google::protobuf::Descriptor* ChannelInfo_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  ChannelInfo_reflection_ = NULL;
const ::google::protobuf::Descriptor* ChannelState_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  ChannelState_reflection_ = NULL;
const ::google::protobuf::EnumDescriptor* ChannelState_PrivacyLevel_descriptor_ = NULL;
const ::google::protobuf::Descriptor* MemberAccountInfo_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  MemberAccountInfo_reflection_ = NULL;
const ::google::protobuf::Descriptor* MemberState_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  MemberState_reflection_ = NULL;
const ::google::protobuf::Descriptor* Member_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  Member_reflection_ = NULL;
const ::google::protobuf::Descriptor* SubscriberId_descriptor_ = NULL;
const ::google::protobuf::internal::GeneratedMessageReflection*
  SubscriberId_reflection_ = NULL;

}  // namespace

// 0x0000000141213090
void protobuf_ShutdownFile_bgs_2flow_2fpb_2fclient_2fchannel_5ftypes_2eproto() {
  delete Message::default_instance_;
  delete Message_reflection_;
  delete ListChannelsOptions::default_instance_;
  delete ListChannelsOptions_reflection_;
  delete ChannelDescription::default_instance_;
  delete ChannelDescription_reflection_;
  delete ChannelInfo::default_instance_;
  delete ChannelInfo_reflection_;
  delete ChannelState::default_instance_;
  delete ChannelState_reflection_;
  delete ChannelState::_default_channel_type_;   // 0x0000000141D211E8
  delete MemberAccountInfo::default_instance_;
  delete MemberAccountInfo_reflection_;
  delete MemberState::default_instance_;
  delete MemberState_reflection_;
  delete Member::default_instance_;
  delete Member_reflection_;
  delete SubscriberId::default_instance_;
  delete SubscriberId_reflection_;
}

}
}
}
}
