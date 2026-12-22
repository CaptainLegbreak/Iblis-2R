// A protobuf 2.6.1 lite message's ByteSize, as protoc writes it (one repeated string, two uint32).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

class Object_1413D0AD0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline int field1_size() const { return field1_.size(); }
    inline const ::google::protobuf::string& field1(int index) const { return field1_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field1_;
    ::google::protobuf::string* field3_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field4_;
};

// 0x00000001413D0AD0
int Object_1413D0AD0::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0] & 0x000001feu) {
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
    }
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field3());
    }
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
    }
  }
  total_size += 1 * this->field1_size();
  for (int i = 0; i < this->field1_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->field1(i));
  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
