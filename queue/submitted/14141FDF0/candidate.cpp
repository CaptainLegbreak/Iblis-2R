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

class Object_14141F170 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x000000014141F170
};

class Message_14141FDF0 : public ::google::protobuf::MessageLite
{
public:
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::string& field_38(int index) const { return field_38_.Get(index); }
    inline int field_50_size() const { return field_50_.size(); }
    inline const ::google::protobuf::string& field_50(int index) const { return field_50_.Get(index); }
    inline int field_68_size() const { return field_68_.size(); }
    inline const ::google::protobuf::string& field_68(int index) const { return field_68_.Get(index); }
    inline int field_80_size() const { return field_80_.size(); }
    inline const Object_14141F170& field_80(int index) const { return field_80_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_38_;   // 0x38
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_50_;   // 0x50
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_68_;   // 0x68
    ::google::protobuf::RepeatedPtrField< Object_14141F170 > field_80_;   // 0x80
};

// 0x000000014141FDF0
int Message_14141FDF0::ByteSize() const {
  int total_size = 0;

  // repeated string
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_38(i));
  }

  // repeated string
  total_size += 1 * this->field_50_size();
  for (int i = 0; i < this->field_50_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_50(i));
  }

  // repeated string
  total_size += 1 * this->field_68_size();
  for (int i = 0; i < this->field_68_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field_68(i));
  }

  // repeated .Object_14141F170
  total_size += 1 * this->field_80_size();
  for (int i = 0; i < this->field_80_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_80(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
