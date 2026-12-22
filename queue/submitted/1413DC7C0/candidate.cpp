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

class Object_1413DB8A0 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x00000001413DB8A0
};

class Message_1413DC7C0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_50() const { return *field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_58() const { return field_58_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_5c() const { return field_5c_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_78() const { return field_78_; }
    inline int field_60_size() const { return field_60_.size(); }
    inline const Object_1413DB8A0& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::uint32 field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    ::google::protobuf::string* field_50_;   // 0x50
    ::google::protobuf::uint32 field_58_;   // 0x58
    ::google::protobuf::uint32 field_5c_;   // 0x5C
    ::google::protobuf::RepeatedPtrField< Object_1413DB8A0 > field_60_;   // 0x60
    ::google::protobuf::uint32 field_78_;   // 0x78
};

// 0x00000001413DC7C0
int Message_1413DC7C0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_40());
    }

    // optional uint32
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_48());
    }

    // optional uint32
    if (has_field_4c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_4c());
    }

    // optional string
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_50());
    }

    // optional uint32
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_58());
    }

    // optional uint32
    if (has_field_5c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_5c());
    }

    // optional uint32
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_78());
    }

  }
  // repeated .Object_1413DB8A0
  total_size += 1 * this->field_60_size();
  for (int i = 0; i < this->field_60_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
