// A protobuf 2.6 generated message's ByteSize as protoc 2.6.1 writes it: fifteen optional bools, then the unknown
// fields.
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"



class Message_1412379A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field1_;
    bool field2_;
    bool field3_;
    bool field4_;
    bool field5_;
    bool field6_;
    bool field7_;
    bool field8_;
    bool field9_;
    bool field10_;
    bool field11_;
    bool field12_;
    bool field13_;
    bool field14_;
    bool field15_;
};

// 0x00000001412379A0
int Message_1412379A0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool field1 = 1;
    if (has_field1()) {
      total_size += 1 + 1;
    }

    // optional bool field2 = 2;
    if (has_field2()) {
      total_size += 1 + 1;
    }

    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

    // optional bool field4 = 4;
    if (has_field4()) {
      total_size += 1 + 1;
    }

    // optional bool field5 = 5;
    if (has_field5()) {
      total_size += 1 + 1;
    }

    // optional bool field6 = 6;
    if (has_field6()) {
      total_size += 1 + 1;
    }

    // optional bool field7 = 7;
    if (has_field7()) {
      total_size += 1 + 1;
    }

    // optional bool field8 = 8;
    if (has_field8()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool field9 = 9;
    if (has_field9()) {
      total_size += 1 + 1;
    }

    // optional bool field10 = 10;
    if (has_field10()) {
      total_size += 1 + 1;
    }

    // optional bool field11 = 11;
    if (has_field11()) {
      total_size += 1 + 1;
    }

    // optional bool field12 = 12;
    if (has_field12()) {
      total_size += 1 + 1;
    }

    // optional bool field13 = 13;
    if (has_field13()) {
      total_size += 1 + 1;
    }

    // optional bool field14 = 14;
    if (has_field14()) {
      total_size += 1 + 1;
    }

    // optional bool field15 = 15;
    if (has_field15()) {
      total_size += 1 + 1;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
