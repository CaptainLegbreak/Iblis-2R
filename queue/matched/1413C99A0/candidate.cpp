// A protobuf 2.6.1 lite message's ByteSize (unknown fields kept as a string)
// as protoc 2.6.1 writes it (drafted from its own code from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Object_1413C80C0 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x00000001413C80C0
};

class Message_1413C99A0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Object_1413C80C0& field_40() const {
      return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_;
    }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_bit7() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::string& field_80() const { return *field_80_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_88() const { return *field_88_; }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::string& field_90() const { return *field_90_; }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field_98() const { return *field_98_; }
    inline int field_68_size() const { return field_68_.size(); }
    inline const ::google::protobuf::string& field_68(int index) const { return field_68_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_1413C99A0* default_instance_;   // 0x0000000141E106C0
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    Object_1413C80C0* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::uint32 field_60_;   // 0x60
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_68_;   // 0x68
    ::google::protobuf::string* field_80_;   // 0x80
    ::google::protobuf::string* field_88_;   // 0x88
    ::google::protobuf::string* field_90_;   // 0x90
    ::google::protobuf::string* field_98_;   // 0x98
};

// 0x00000001413C99A0
int Message_1413C99A0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional .Object_1413C80C0
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40());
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

    // optional string
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_58());
    }

    // optional uint32
    if (has_field_54()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_54());
    }

    // optional uint32
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_60());
    }

    // optional bool
    if (has_bit7()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[9 / 32] & (0xffu << (9 % 32))) {
    // optional string
    if (has_field_80()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_80());
    }

    // optional string
    if (has_field_88()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_88());
    }

    // optional string
    if (has_field_90()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_90());
    }

    // optional string
    if (has_field_98()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_98());
    }

  }
  // repeated string
  total_size += 1 * this->field_68_size();
  for (int i = 0; i < this->field_68_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_68(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
