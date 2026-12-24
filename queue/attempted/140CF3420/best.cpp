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

class Object_1406D8F30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint64 field_38() const { return field_38_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::uint64 field_38_;   // 0x38
};

__forceinline int Object_1406D8F30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
    }

    // optional uint32
    if (has_field_24()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_24());
    }

    // optional string
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_30());
    }

    // optional uint64
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_38());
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

// Object_1406D8F30::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406D9820
__declspec(noinline) int ByteSize_1406D9820(const Object_1406D8F30& value)
{
    return value.Object_1406D8F30::ByteSize();
}

}  // namespace

class Object_1406CD9E0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
};

__forceinline int Object_1406CD9E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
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
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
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

// Object_1406CD9E0::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406CE270
__declspec(noinline) int ByteSize_1406CE270(const Object_1406CD9E0& value)
{
    return value.Object_1406CD9E0::ByteSize();
}

}  // namespace

class Message_1406D0BA0_38 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1406D0BA0_38::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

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

class Message_1406D0BA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_bit7() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1406D0BA0_38& field_38() const {
      return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1406D0BA0* default_instance_;   // 0x0000000141CEDC08
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    char aUnknown028[0x2C - 0x28];
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::string* field_30_;   // 0x30
    Message_1406D0BA0_38* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
};

__forceinline int Message_1406D0BA0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit3()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit4()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_2c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_2c());
    }

    // optional string
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_30());
    }

    // optional bool
    if (has_bit7()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional .Message_1406D0BA0_38
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_38().Message_1406D0BA0_38::ByteSize());
    }

    // optional uint32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_40());
    }

    // optional uint32
    if (has_field_44()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_44());
    }

    // optional uint32
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_50());
    }

    // optional string
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_48());
    }

    // optional uint32
    if (has_field_54()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_54());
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

// Message_1406D0BA0::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406D0BA0
__declspec(noinline) int ByteSize_1406D0BA0(const Message_1406D0BA0& value)
{
    return value.Message_1406D0BA0::ByteSize();
}

}  // namespace

class Message_1406EAF60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_28() const { return field_28_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::int32 field_28_;   // 0x28
};

__forceinline int Message_1406EAF60::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_28());
    }

    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406EAF60>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406EAF60
__declspec(noinline) int MessageSize_1406EAF60(const Message_1406EAF60& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406EAF60::ByteSize());
}

}  // namespace

class Message_1406B57D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1406EAF60& field_28(int index) const { return field_28_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1406EAF60 > field_28_;   // 0x28
};

__forceinline int Message_1406B57D0::ByteSize() const {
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
  // repeated .Message_1406EAF60
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += MessageSize_1406EAF60(this->field_28(i));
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406B57D0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406B57D0
__declspec(noinline) int MessageSize_1406B57D0(const Message_1406B57D0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406B57D0::ByteSize());
}

}  // namespace

class Object_1406E0050 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
};

__forceinline int Object_1406E0050::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional uint64
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_28());
    }

    // optional uint32
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_30());
    }

    // optional uint32
    if (has_field_34()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_34());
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

// Object_1406E0050::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406E07D0
__declspec(noinline) int ByteSize_1406E07D0(const Object_1406E0050& value)
{
    return value.Object_1406E0050::ByteSize();
}

}  // namespace

class Message_1406E6CE0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
};

__forceinline int Message_1406E6CE0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_18());
    }

    // optional uint32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_1c());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional uint64
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_28());
    }

    // optional fixed32
    if (has_bit4()) {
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

// Message_1406E6CE0::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406E6CE0
__declspec(noinline) int ByteSize_1406E6CE0(const Message_1406E6CE0& value)
{
    return value.Message_1406E6CE0::ByteSize();
}

}  // namespace

class Message_1406A88E0 : public ::google::protobuf::Message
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

__forceinline int Message_1406A88E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406A88E0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406A88E0
__declspec(noinline) int MessageSize_1406A88E0(const Message_1406A88E0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A88E0::ByteSize());
}

}  // namespace

class Message_1406A8970 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    char aUnknown01C[0x20 - 0x1C];
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Message_1406A8970::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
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

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406A8970>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406A8970
__declspec(noinline) int MessageSize_1406A8970(const Message_1406A8970& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A8970::ByteSize());
}

}  // namespace

class Object_1406DA530 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field_1c() const { return field_1c_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field_28() const { return field_28_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::int32 field_34() const { return field_34_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::int32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::int32 field_44() const { return field_44_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::int32 field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::int32 field_4c() const { return field_4c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::int32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::int32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline ::google::protobuf::int32 field_58() const { return field_58_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::int32 field_5c() const { return field_5c_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::int32 field_60() const { return field_60_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::int32 field_64() const { return field_64_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::int32 field_68() const { return field_68_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field_18_;   // 0x18
    ::google::protobuf::int32 field_1c_;   // 0x1C
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::int32 field_28_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::int32 field_30_;   // 0x30
    ::google::protobuf::int32 field_34_;   // 0x34
    ::google::protobuf::int32 field_38_;   // 0x38
    ::google::protobuf::int32 field_3c_;   // 0x3C
    ::google::protobuf::int32 field_40_;   // 0x40
    ::google::protobuf::int32 field_44_;   // 0x44
    ::google::protobuf::int32 field_48_;   // 0x48
    ::google::protobuf::int32 field_4c_;   // 0x4C
    ::google::protobuf::int32 field_50_;   // 0x50
    ::google::protobuf::int32 field_54_;   // 0x54
    ::google::protobuf::int32 field_58_;   // 0x58
    ::google::protobuf::int32 field_5c_;   // 0x5C
    ::google::protobuf::int32 field_60_;   // 0x60
    ::google::protobuf::int32 field_64_;   // 0x64
    ::google::protobuf::int32 field_68_;   // 0x68
};

__forceinline int Object_1406DA530::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_18());
    }

    // optional int32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_1c());
    }

    // optional int32
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_28());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional uint32
    if (has_field_2c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_2c());
    }

    // optional int32
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_30());
    }

    // optional int32
    if (has_field_34()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_34());
    }

    // optional int32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_38());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional int32
    if (has_field_3c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_3c());
    }

    // optional int32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_40());
    }

    // optional int32
    if (has_field_44()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_44());
    }

    // optional int32
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_48());
    }

    // optional int32
    if (has_field_4c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_4c());
    }

    // optional int32
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_50());
    }

    // optional int32
    if (has_field_54()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_54());
    }

    // optional int32
    if (has_field_58()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_58());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional int32
    if (has_field_5c()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_5c());
    }

    // optional int32
    if (has_field_60()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_60());
    }

    // optional int32
    if (has_field_64()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_64());
    }

    // optional int32
    if (has_field_68()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_68());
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

// Object_1406DA530::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406DB770
__declspec(noinline) int ByteSize_1406DB770(const Object_1406DA530& value)
{
    return value.Object_1406DA530::ByteSize();
}

}  // namespace

class Object_1406E13D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_24() const { return field_24_; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_bit5() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_bit6() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::int32 field_24_;   // 0x24
};

__forceinline int Object_1406E13D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_18());
    }

    // optional uint32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_1c());
    }

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

    // optional int32
    if (has_field_24()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_24());
    }

    // optional bool
    if (has_bit4()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit5()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit6()) {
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

// Object_1406E13D0::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406E1AF0
__declspec(noinline) int ByteSize_1406E1AF0(const Object_1406E13D0& value)
{
    return value.Object_1406E13D0::ByteSize();
}

}  // namespace

class Message_1406A8AB0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_bit1() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    char aUnknown018[0x1C - 0x18];
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Message_1406A8AB0::ByteSize() const {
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

    // optional uint32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_1c());
    }

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406A8AB0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406A8AB0
__declspec(noinline) int MessageSize_1406A8AB0(const Message_1406A8AB0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A8AB0::ByteSize());
}

}  // namespace

class Object_1406DD830 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_bit5() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_bit6() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_34() const { return field_34_; }
    inline bool has_bit10() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::uint32 field_58() const { return field_58_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::uint32 field_5c() const { return field_5c_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline ::google::protobuf::uint32 field_64() const { return field_64_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00400000u) != 0; }
    inline ::google::protobuf::int32 field_68() const { return field_68_; }
    inline bool has_bit23() const { return (_has_bits_[0] & 0x00800000u) != 0; }
    inline bool has_field_6c() const { return (_has_bits_[0] & 0x01000000u) != 0; }
    inline ::google::protobuf::uint32 field_6c() const { return field_6c_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x02000000u) != 0; }
    inline ::google::protobuf::uint32 field_70() const { return field_70_; }
    inline bool has_field_74() const { return (_has_bits_[0] & 0x04000000u) != 0; }
    inline ::google::protobuf::uint32 field_74() const { return field_74_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x08000000u) != 0; }
    inline ::google::protobuf::uint32 field_78() const { return field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::int32 field_2c_;   // 0x2C
    ::google::protobuf::int32 field_30_;   // 0x30
    ::google::protobuf::int32 field_34_;   // 0x34
    ::google::protobuf::uint32 field_38_;   // 0x38
    char aUnknown03C[0x40 - 0x3C];
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::uint32 field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::uint32 field_58_;   // 0x58
    ::google::protobuf::uint32 field_5c_;   // 0x5C
    ::google::protobuf::uint32 field_60_;   // 0x60
    ::google::protobuf::uint32 field_64_;   // 0x64
    ::google::protobuf::int32 field_68_;   // 0x68
    ::google::protobuf::uint32 field_6c_;   // 0x6C
    ::google::protobuf::uint32 field_70_;   // 0x70
    ::google::protobuf::uint32 field_74_;   // 0x74
    ::google::protobuf::uint32 field_78_;   // 0x78
};

__forceinline int Object_1406DD830::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_18());
    }

    // optional uint32
    if (has_field_1c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_1c());
    }

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_20());
    }

    // optional uint32
    if (has_field_24()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_24());
    }

    // optional uint32
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_28());
    }

    // optional bool
    if (has_bit5()) {
      total_size += 1 + 1;
    }

    // optional bool
    if (has_bit6()) {
      total_size += 1 + 1;
    }

    // optional int32
    if (has_field_2c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_2c());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional int32
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_30());
    }

    // optional int32
    if (has_field_34()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_34());
    }

    // optional bool
    if (has_bit10()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_38());
    }

    // optional uint32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_40());
    }

    // optional uint32
    if (has_field_44()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_44());
    }

    // optional uint32
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_48());
    }

    // optional uint32
    if (has_field_4c()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_4c());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional uint32
    if (has_field_50()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_50());
    }

    // optional uint32
    if (has_field_54()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_54());
    }

    // optional uint32
    if (has_field_58()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_58());
    }

    // optional uint32
    if (has_field_5c()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_5c());
    }

    // optional uint32
    if (has_field_60()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_60());
    }

    // optional uint32
    if (has_field_64()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_64());
    }

    // optional int32
    if (has_field_68()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_68());
    }

    // optional bool
    if (has_bit23()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    // optional uint32
    if (has_field_6c()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_6c());
    }

    // optional uint32
    if (has_field_70()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_70());
    }

    // optional uint32
    if (has_field_74()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_74());
    }

    // optional uint32
    if (has_field_78()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_78());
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

// Object_1406DD830::ByteSize, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406DED10
__declspec(noinline) int ByteSize_1406DED10(const Object_1406DD830& value)
{
    return value.Object_1406DD830::ByteSize();
}

}  // namespace

class Message_1406A8CB0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field_18() const { return field_18_; }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field_18_;   // 0x18
    char aUnknown01C[0x20 - 0x1C];
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline int Message_1406A8CB0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool
    if (has_bit0()) {
      total_size += 1 + 1;
    }

    // optional int32
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_18());
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

    // optional uint32
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406A8CB0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406A8CB0
__declspec(noinline) int MessageSize_1406A8CB0(const Message_1406A8CB0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A8CB0::ByteSize());
}

}  // namespace

class Message_1406B58D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
};

__forceinline int Message_1406B58D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_28());
    }

    // optional string
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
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

// WireFormatLite::MessageSizeNoVirtual<Message_1406B58D0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406B58D0
__declspec(noinline) int MessageSize_1406B58D0(const Message_1406B58D0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406B58D0::ByteSize());
}

}  // namespace

class Message_140CF3420 : public ::google::protobuf::Message
{
public:
    static inline bool has_field_18(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    static inline bool has_field_20(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    static inline bool has_field_28(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000004u) != 0; }
    inline const Object_1406D8F30& field_28(const Message_140CF3420* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    static inline bool has_field_30(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000008u) != 0; }
    inline const Object_1406CD9E0& field_30(const Message_140CF3420* default_instance) const {
      return field_30_ != NULL ? *field_30_ : *default_instance->field_30_;
    }
    static inline bool has_field_38(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000010u) != 0; }
    inline const Message_1406D0BA0& field_38(const Message_140CF3420* default_instance) const {
      return field_38_ != NULL ? *field_38_ : *default_instance->field_38_;
    }
    static inline bool has_field_40(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000020u) != 0; }
    inline const Message_1406B57D0& field_40(const Message_140CF3420* default_instance) const {
      return field_40_ != NULL ? *field_40_ : *default_instance->field_40_;
    }
    static inline bool has_field_60(::google::protobuf::uint32 has_bits) { return (has_bits & 0x00000080u) != 0; }
    inline const Object_1406E0050& field_60(const Message_140CF3420* default_instance) const {
      return field_60_ != NULL ? *field_60_ : *default_instance->field_60_;
    }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1406E6CE0& field_68(const Message_140CF3420* default_instance) const {
      return field_68_ != NULL ? *field_68_ : *default_instance->field_68_;
    }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const Message_1406A88E0& field_70(const Message_140CF3420* default_instance) const {
      return field_70_ != NULL ? *field_70_ : *default_instance->field_70_;
    }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const Message_1406A8970& field_78(const Message_140CF3420* default_instance) const {
      return field_78_ != NULL ? *field_78_ : *default_instance->field_78_;
    }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const Object_1406DA530& field_80(const Message_140CF3420* default_instance) const {
      return field_80_ != NULL ? *field_80_ : *default_instance->field_80_;
    }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const Object_1406E13D0& field_88(const Message_140CF3420* default_instance) const {
      return field_88_ != NULL ? *field_88_ : *default_instance->field_88_;
    }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const Message_1406A8AB0& field_90(const Message_140CF3420* default_instance) const {
      return field_90_ != NULL ? *field_90_ : *default_instance->field_90_;
    }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const Object_1406DD830& field_98(const Message_140CF3420* default_instance) const {
      return field_98_ != NULL ? *field_98_ : *default_instance->field_98_;
    }
    inline bool has_field_a0() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const Message_1406A8CB0& field_a0(const Message_140CF3420* default_instance) const {
      return field_a0_ != NULL ? *field_a0_ : *default_instance->field_a0_;
    }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_1406B58D0& field_48(int index) const { return field_48_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140CF3420* default_instance_;   // 0x0000000141CFC6B0
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    Object_1406D8F30* field_28_;   // 0x28
    Object_1406CD9E0* field_30_;   // 0x30
    Message_1406D0BA0* field_38_;   // 0x38
    Message_1406B57D0* field_40_;   // 0x40
    ::google::protobuf::RepeatedPtrField< Message_1406B58D0 > field_48_;   // 0x48
    Object_1406E0050* field_60_;   // 0x60
    Message_1406E6CE0* field_68_;   // 0x68
    Message_1406A88E0* field_70_;   // 0x70
    Message_1406A8970* field_78_;   // 0x78
    Object_1406DA530* field_80_;   // 0x80
    Object_1406E13D0* field_88_;   // 0x88
    Message_1406A8AB0* field_90_;   // 0x90
    Object_1406DD830* field_98_;   // 0x98
    Message_1406A8CB0* field_a0_;   // 0xA0
};

// 0x0000000140CF3420
int Message_140CF3420::ByteSize() const {
  int total_size = 0;

  // read once for the function, as the image does (LTCG)
  const Message_140CF3420* default_instance = default_instance_;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    ::google::protobuf::uint32 has_bits = _has_bits_[0];
    // optional string
    if (has_field_18(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_18());
    }

    // optional string
    if (has_field_20(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional .Object_1406D8F30
    if (has_field_28(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406D9820(this->field_28(default_instance)));
      has_bits = _has_bits_[0];
    }

    // optional .Object_1406CD9E0
    if (has_field_30(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406CE270(this->field_30(default_instance)));
      has_bits = _has_bits_[0];
    }

    // optional .Message_1406D0BA0
    if (has_field_38(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406D0BA0(this->field_38(default_instance)));
      has_bits = _has_bits_[0];
    }

    // optional .Message_1406B57D0
    if (has_field_40(has_bits)) {
      const int size = MessageSize_1406B57D0(this->field_40(default_instance));
      has_bits = _has_bits_[0];
      default_instance = default_instance_;   // again, behind this call, as the image does
      total_size += 1 + size;
    }

    // optional .Object_1406E0050
    if (has_field_60(has_bits)) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406E07D0(this->field_60(default_instance)));
      has_bits = _has_bits_[0];
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional .Message_1406E6CE0
    if (has_field_68()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406E6CE0(this->field_68(default_instance)));
    }

    // optional .Message_1406A88E0
    if (has_field_70()) {
      total_size += 1 +
        MessageSize_1406A88E0(this->field_70(default_instance));
    }

    // optional .Message_1406A8970
    if (has_field_78()) {
      total_size += 1 +
        MessageSize_1406A8970(this->field_78(default_instance));
    }

    // optional .Object_1406DA530
    if (has_field_80()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406DB770(this->field_80(default_instance)));
    }

    // optional .Object_1406E13D0
    if (has_field_88()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406E1AF0(this->field_88(default_instance)));
    }

    // optional .Message_1406A8AB0
    if (has_field_90()) {
      total_size += 1 +
        MessageSize_1406A8AB0(this->field_90(default_instance));
    }

    // optional .Object_1406DD830
    if (has_field_98()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(ByteSize_1406DED10(this->field_98(default_instance)));
    }

    // optional .Message_1406A8CB0
    if (has_field_a0()) {
      total_size += 2 +
        MessageSize_1406A8CB0(this->field_a0(default_instance));
    }

  }
  // repeated .Message_1406B58D0
  total_size += 1 * this->field_48_size();
  for (int i = 0; i < this->field_48_size(); i++) {
    total_size += MessageSize_1406B58D0(this->field_48(i));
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
