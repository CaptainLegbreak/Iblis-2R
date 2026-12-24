// A protobuf 2.6.1 lite message's ByteSize, as protoc writes it (unknown fields kept as a string): two optional
// uint64 fields. VarintSize64 stays out of line (wire_format_ltcg.h), and LTCG knew it
// leaves r8/r9 alone, so the message and the has-bits stay there across the call.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Child_14137E500 : public ::google::protobuf::MessageLite
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Child_14137E500>(const Child_14137E500& value);   // 0x00000001413680A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14148D400 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline int field5_size() const { return field5_.size(); }
    inline const Child_14137E500& field5(int index) const { return field5_.Get(index); }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;                                // 0x38
    ::google::protobuf::uint64 field2_;                                 // 0x40
    double field4_;                                                     // 0x48
    ::google::protobuf::int32 field3_;                                  // 0x50
    ::google::protobuf::uint32 field6_;                                 // 0x54
    ::google::protobuf::RepeatedPtrField< Child_14137E500 > field5_;    // 0x58
};

// 0x000000014148D400
int Object_14148D400::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bytes field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field1());
    }

    // optional uint64 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field2());
    }

    // optional int32 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field3());
    }

    // optional double field4 = 4;
    if (has_field4()) {
      total_size += 1 + 8;
    }

    // optional uint32 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field6());
    }

  }
  // repeated .Child_14137E500 field5 = 5;
  total_size += 1 * this->field5_size();
  for (int i = 0; i < this->field5_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field5(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
