// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

namespace google {
namespace protobuf {
template <typename T> class RepeatedField;
}  // namespace protobuf
}  // namespace google
void sub_0000000140A7B6B0(::google::protobuf::RepeatedField<::google::protobuf::uint64>* field, int new_size);   // 0x0000000140A7B6B0
bool sub_0000000141296230(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int64>* values);   // 0x0000000141296230
namespace google {
namespace protobuf {
template <> inline void RepeatedField<int64>::Reserve(int new_size) { sub_0000000140A7B6B0(reinterpret_cast<RepeatedField<uint64>*>(this), new_size); }
}  // namespace protobuf
}  // namespace google

class Object_1412C34E0
{
public:
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001412C35C0
};
struct Value_14128DF60;
struct Owner_14128DF60;
Value_14128DF60* sub_000000014128DF60(Owner_14128DF60* pThis);   // 0x000000014128DF60

struct Message_1412920C0
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    int _cached_size_;                                      // 0x14
    Object_1412C34E0* field1_;                              // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::int64> field2_;   // 0x20

    inline Object_1412C34E0* mutable_field1() { return reinterpret_cast<Object_1412C34E0*>(sub_000000014128DF60(reinterpret_cast<Owner_14128DF60*>(this))); }
};

// WireFormatLite::ReadRepeatedPrimitive<int64, TYPE_SINT64> of protobuf 2.6.1
static __forceinline bool ReadRepeatedPrimitive(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                                                ::google::protobuf::RepeatedField< ::google::protobuf::int64>* values)
{
  using ::google::protobuf::internal::WireFormatLite;
  (void)tag_size;  // unused.
  ::google::protobuf::int64 value;
  if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int64, WireFormatLite::TYPE_SINT64>(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int64, WireFormatLite::TYPE_SINT64>(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}

// 0x00000001412920C0
bool MergePartialFromCodedStream(Message_1412920C0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // repeated sint64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((ReadRepeatedPrimitive(1, 16, input, &pThis->field2_)));
        } else if (tag == 18) {
          DO_((sub_0000000141296230(input, &pThis->field2_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, &pThis->_unknown_fields_));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
