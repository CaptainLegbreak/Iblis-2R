// bgs::protocol::channel::v1::ListChannelsOptions::mutable_attribute_filter, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ListChannelsOptions_attribute_filter
#include "bgs/low/pb/client/channel_types.pb.h"
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::AttributeFilter::SharedCtor() {
  _cached_size_ = 0;
  op_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::AttributeFilter::AttributeFilter()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.AttributeFilter)
}

IBLIS_SHDTOR void bgs::protocol::AttributeFilter::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::AttributeFilter::~AttributeFilter() {
  // @@protoc_insertion_point(destructor:bgs.protocol.AttributeFilter)
  SharedDtor();
}

// 0x0000000141212220
::bgs::protocol::AttributeFilter* bgs::protocol::channel::v1::ListChannelsOptions::mutable_attribute_filter() {
  set_has_attribute_filter();
  if (attribute_filter_ == NULL) attribute_filter_ = new ::bgs::protocol::AttributeFilter;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.ListChannelsOptions.attribute_filter)
  return attribute_filter_;
}
