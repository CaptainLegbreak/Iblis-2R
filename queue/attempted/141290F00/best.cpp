// A protobuf 2.6 generated message's ByteSize
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141292630 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141292630
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_141292630>(const Message_141292630& value) {
  return LengthDelimitedSize(value.Message_141292630::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295F70 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
};

__forceinline int Message_141295F70::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional uint64
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_20());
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295F70>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295F70
__declspec(noinline) int MessageSize_141295F70(const Message_141295F70& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295F70::ByteSize());
}

}  // namespace

class Message_141295830 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295F70& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline int field_20_size() const { return field_20_.size(); }
    inline ::google::protobuf::uint64 field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141295830* default_instance_;   // 0x0000000141E103D0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295F70* field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64 > field_20_;   // 0x20
};

__forceinline int Message_141295830::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141295F70
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_141295F70(this->field_18());
    }

  }
  // repeated uint64
  {
    int data_size = 0;
    for (int i = 0; i < this->field_20_size(); i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::UInt64Size(
        this->field_20(i));
    }
    total_size += 1 * this->field_20_size() + data_size;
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295830>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295830
__declspec(noinline) int MessageSize_141295830(const Message_141295830& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295830::ByteSize());
}

}  // namespace

class Message_141295910_18 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_141295910_18::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit1()) {
      total_size += 1 + 4;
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

class Message_141295910 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295910_18& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline int field_20_size() const { return field_20_.size(); }
    inline ::google::protobuf::uint32 field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141295910* default_instance_;   // 0x0000000141E103E0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295910_18* field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_20_;   // 0x20
};

__forceinline int Message_141295910::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141295910_18
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_18().Message_141295910_18::ByteSize());
    }

  }
  // repeated fixed32
  {
    int data_size = 0;
    data_size = 4 * this->field_20_size();
    total_size += 1 * this->field_20_size() + data_size;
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295910>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295910
__declspec(noinline) int MessageSize_141295910(const Message_141295910& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295910::ByteSize());
}

}  // namespace

class Message_141295A50 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295F70& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::string& field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141295A50* default_instance_;   // 0x0000000141E103B0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295F70* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_20_;   // 0x20
};

__forceinline int Message_141295A50::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141295F70
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_141295F70(this->field_18());
    }

  }
  // repeated string
  total_size += 1 * this->field_20_size();
  for (int i = 0; i < this->field_20_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_20(i));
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295A50>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295A50
__declspec(noinline) int MessageSize_141295A50(const Message_141295A50& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295A50::ByteSize());
}

}  // namespace

class Message_141295CE0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field_1c() const { return field_1c_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x1C - 0x18];
    ::google::protobuf::int32 field_1c_;   // 0x1C
};

__forceinline int Message_141295CE0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional int32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_1c());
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295CE0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295CE0
__declspec(noinline) int MessageSize_141295CE0(const Message_141295CE0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295CE0::ByteSize());
}

}  // namespace

class Message_141295B60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295F70& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141295B60* default_instance_;   // 0x0000000141E103A0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295F70* field_18_;   // 0x18
    char aUnknown020[0x28 - 0x20];
    union { Message_141292630* case3_; Message_141295830* case4_; Message_141295910* case5_; Message_141295A50* case6_; Message_141295CE0* case7_; Message_141295A50* case8_; } union_28_;   // 0x28
    ::google::protobuf::uint32 union_28_case_;   // 0x30
};

__forceinline int Message_141295B60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141295F70
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_141295F70(this->field_18());
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

  }
  switch (static_cast<int>(union_28_case_)) {
    // optional Message_141292630 = 3;
    case 3: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_28_.case3_);
      break;
    }
    // optional Message_141295830 = 4;
    case 4: {
      total_size += 1 +
        MessageSize_141295830(*union_28_.case4_);
      break;
    }
    // optional Message_141295910 = 5;
    case 5: {
      total_size += 1 +
        MessageSize_141295910(*union_28_.case5_);
      break;
    }
    // optional Message_141295A50 = 6;
    case 6: {
      total_size += 1 +
        MessageSize_141295A50(*union_28_.case6_);
      break;
    }
    // optional Message_141295CE0 = 7;
    case 7: {
      total_size += 1 +
        MessageSize_141295CE0(*union_28_.case7_);
      break;
    }
    // optional Message_141295A50 = 8;
    case 8: {
      total_size += 1 +
        MessageSize_141295A50(*union_28_.case8_);
      break;
    }
    case 0: {
      break;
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_141295B60>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x0000000141295B60
__declspec(noinline) int MessageSize_141295B60(const Message_141295B60& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_141295B60::ByteSize());
}

}  // namespace

class Message_141290F00_18_6 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_141290F00_18_6::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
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

class Message_141290F00 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { Message_141292630* case1_; Message_141295830* case2_; Message_141295910* case3_; Message_141295A50* case4_; Message_141295B60* case5_; Message_141290F00_18_6* case6_; Message_141295CE0* case7_; Message_141295A50* case8_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x0000000141290F00
int Message_141290F00::ByteSize() const {
  int total_size = 0;

  switch (static_cast<int>(union_18_case_)) {
    // optional Message_141292630 = 1;
    case 1: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_18_.case1_);
      break;
    }
    // optional Message_141295830 = 2;
    case 2: {
      total_size += 1 +
        MessageSize_141295830(*union_18_.case2_);
      break;
    }
    // optional Message_141295910 = 3;
    case 3: {
      total_size += 1 +
        MessageSize_141295910(*union_18_.case3_);
      break;
    }
    // optional Message_141295A50 = 4;
    case 4: {
      total_size += 1 +
        MessageSize_141295A50(*union_18_.case4_);
      break;
    }
    // optional Message_141295B60 = 5;
    case 5: {
      total_size += 1 +
        MessageSize_141295B60(*union_18_.case5_);
      break;
    }
    // optional Message_141290F00_18_6 = 6;
    case 6: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          union_18_.case6_->Message_141290F00_18_6::ByteSize());
      break;
    }
    // optional Message_141295CE0 = 7;
    case 7: {
      total_size += 1 +
        MessageSize_141295CE0(*union_18_.case7_);
      break;
    }
    // optional Message_141295A50 = 8;
    case 8: {
      total_size += 1 +
        MessageSize_141295A50(*union_18_.case8_);
      break;
    }
    case 0: {
      break;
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
