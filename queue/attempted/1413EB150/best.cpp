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

class Object_1413E9C20 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x00000001413E9C20
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Object_1413E9C20>(const Object_1413E9C20& value) {
  return LengthDelimitedSize(value.Object_1413E9C20::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1413EB150_38 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Object_1413E9C20& field_38(const Message_1413EB150_38* default_instance) const {
      return field_38_ != NULL ? *field_38_ : *default_instance->field_38_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_1413EB150_38* default_instance_;   // 0x0000000141E107F0
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Object_1413E9C20* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
};

// sized inline: LTCG inlined this message's ByteSize
__forceinline int Message_1413EB150_38::ByteSize() const {
  int total_size = 0;

  // read once for the function, as the image does (LTCG)
  const Message_1413EB150_38* default_instance = default_instance_;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Object_1413E9C20
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38(default_instance));
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_40());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

class Message_1413EB150 : public ::google::protobuf::MessageLite
{
public:
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_1413EB150_38& field_38(int index) const { return field_38_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1413EB150_38 > field_38_;   // 0x38
};

// 0x00000001413EB150
int Message_1413EB150::ByteSize() const {
  int total_size = 0;

  // repeated .Message_1413EB150_38
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          this->field_38(i).Message_1413EB150_38::ByteSize());
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
