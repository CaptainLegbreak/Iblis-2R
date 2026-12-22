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

class Message_1413C2370_50 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline int field_40_size() const { return field_40_.size(); }
    inline const ::google::protobuf::string& field_40(int index) const { return field_40_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413C2370_50::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

  }
  // repeated string
  total_size += 1 * this->field_40_size();
  for (int i = 0; i < this->field_40_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_40(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413C2370 : public ::google::protobuf::MessageLite
{
public:
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::string& field_38(int index) const { return field_38_.Get(index); }
    inline int field_50_size() const { return field_50_.size(); }
    inline const Message_1413C2370_50& field_50(int index) const { return field_50_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_38_;   // 0x38
    ::google::protobuf::RepeatedPtrField< Message_1413C2370_50 > field_50_;   // 0x50
};

// 0x00000001413C2370
int Message_1413C2370::ByteSize() const {
  int total_size = 0;

  // repeated string
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_38(i));
  }

  // repeated .Message_1413C2370_50
  total_size += 1 * this->field_50_size();
  for (int i = 0; i < this->field_50_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_50(i).Message_1413C2370_50::ByteSize());
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
