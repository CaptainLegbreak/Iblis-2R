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

class Message_14110B6B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Message_14110B6B0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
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

// WireFormatLite::MessageSizeNoVirtual<Message_14110B6B0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110B6B0
__declspec(noinline) int MessageSize_14110B6B0(const Message_14110B6B0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110B6B0::ByteSize());
}

}  // namespace

class Message_1410FCE20 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_bit5() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_14110B6B0& field_28(int index) const { return field_28_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x20 - 0x18];
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_14110B6B0 > field_28_;   // 0x28
    ::google::protobuf::uint64 field_40_;   // 0x40
    ::google::protobuf::uint32 field_48_;   // 0x48
};

__forceinline int Message_1410FCE20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
      total_size += 1 + 1;
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional fixed32
    if (has_bit5()) {
      total_size += 1 + 4;
    }

    // optional uint32
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_48());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint64
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_40());
    }

  }
  // repeated .Message_14110B6B0
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += MessageSize_14110B6B0(this->field_28(i));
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

// Message_1410FCE20::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001410FCE20
__declspec(noinline) int ByteSize_1410FCE20(const Message_1410FCE20& value)
{
    return value.Message_1410FCE20::ByteSize();
}

}  // namespace

class Message_1411043D0_20 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1411043D0_20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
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

class Message_14110C9E0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_bit5() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
};

__forceinline int Message_14110C9E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit1()) {
      total_size += 1 + 1;
    }

    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional fixed32
    if (has_bit3()) {
      total_size += 1 + 4;
    }

    // optional bool
    if (has_bit4()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit5()) {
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_14110C9E0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110C9E0
__declspec(noinline) int MessageSize_14110C9E0(const Message_14110C9E0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110C9E0::ByteSize());
}

}  // namespace

class Message_1411043D0_30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1411043D0_30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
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

class Message_1411043D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1410FCE20& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411043D0_20& field_20(const Message_1411043D0* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14110C9E0& field_28(const Message_1411043D0* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1411043D0_30& field_30(const Message_1411043D0* default_instance) const {
      return field_30_ != NULL ? *field_30_ : *default_instance->field_30_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411043D0* default_instance_;   // 0x0000000141D20640
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1410FCE20* field_18_;   // 0x18
    Message_1411043D0_20* field_20_;   // 0x20
    Message_14110C9E0* field_28_;   // 0x28
    Message_1411043D0_30* field_30_;   // 0x30
};

__forceinline int Message_1411043D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1410FCE20
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1410FCE20(this->field_18()));
    }

    // read once for the group, as the image does (LTCG)
    const Message_1411043D0* default_instance = default_instance_;
    // optional .Message_1411043D0_20
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_20(default_instance).Message_1411043D0_20::ByteSize());
    }

    // optional .Message_14110C9E0
    if (has_field_28()) {
      total_size += 1 +
        MessageSize_14110C9E0(this->field_28(default_instance));
    }

    // optional .Message_1411043D0_30
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_30(default_instance).Message_1411043D0_30::ByteSize());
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

// Message_1411043D0::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001411043D0
__declspec(noinline) int ByteSize_1411043D0(const Message_1411043D0& value)
{
    return value.Message_1411043D0::ByteSize();
}

}  // namespace

class Message_14110AF80 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_14110AF80::ByteSize() const {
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

    // optional fixed32
    if (has_bit2()) {
      total_size += 1 + 4;
    }

    // optional fixed32
    if (has_bit3()) {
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

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_14110AF80>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x000000014110AF80
__declspec(noinline) int MessageSize_14110AF80(const Message_14110AF80& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_14110AF80::ByteSize());
}

}  // namespace

class Message_1411952D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411043D0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14110AF80& field_28() const {
      return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_;
    }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411952D0* default_instance_;   // 0x0000000141D20C50
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411043D0* field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    Message_14110AF80* field_28_;   // 0x28
};

// 0x00000001411952D0
int Message_1411952D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411043D0
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1411043D0(this->field_18()));
    }

    // optional uint64
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_20());
    }

    // optional .Message_14110AF80
    if (has_field_28()) {
      total_size += 1 +
        MessageSize_14110AF80(this->field_28());
    }

    // optional bool
    if (has_bit3()) {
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
