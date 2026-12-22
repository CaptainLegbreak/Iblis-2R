// WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line, with its serializer inlined
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_1411C4B00 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline bool case1() const { return union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline ::google::protobuf::uint64 case2() const { return union_18_.case2_; }
    inline bool has_case3() const { return union_18_case_ == 3; }
    inline double case3() const { return union_18_.case3_; }
    inline bool has_case4() const { return union_18_case_ == 4; }
    inline const ::google::protobuf::string& case4() const { return *union_18_.case4_; }
    inline bool has_case5() const { return union_18_case_ == 5; }
    inline const ::google::protobuf::string& case5() const { return *union_18_.case5_; }
    inline bool has_case6() const { return union_18_case_ == 6; }
    inline ::google::protobuf::uint64 case6() const { return union_18_.case6_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { bool case1_; ::google::protobuf::uint64 case2_; double case3_; ::google::protobuf::string* case4_; ::google::protobuf::string* case5_; ::google::protobuf::uint64 case6_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_1411C4B00::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool case1 = 1;
  if (has_case1()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->case1(), target);
  }

  // optional uint64 case2 = 2;
  if (has_case2()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(2, this->case2(), target);
  }

  // optional double case3 = 3;
  if (has_case3()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteDoubleToArray(3, this->case3(), target);
  }

  // optional string case4 = 4;
  if (has_case4()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(4, this->case4(), target);
  }

  // optional string case5 = 5;
  if (has_case5()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(5, this->case5(), target);
  }

  // optional uint64 case6 = 6;
  if (has_case6()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(6, this->case6(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x00000001411C4B00
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411C4B00>(int field_number, const Message_1411C4B00& value, uint8* target)
{
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411C4B00::GetCachedSize(), target);
  return value.Message_1411C4B00::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
