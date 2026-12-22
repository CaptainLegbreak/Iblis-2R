// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"


struct Object_1411712F0;
struct Message_141189CB0;
Object_1411712F0* sub_00000001411712F0(Message_141189CB0* pThis);   // 0x00000001411712F0
void sub_0000000141189DB0(Message_141189CB0* pThis);   // 0x0000000141189DB0

class Helper_0000000140C60AA0;
bool sub_000000014118DE90(::google::protobuf::io::CodedInputStream* input, Helper_0000000140C60AA0* value);   // 0x000000014118DE90
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60


template <class F> __forceinline IAllocator* GetAllocatorAfter(F tSet)
{
    IAllocator* pAllocator = g_pAllocator;
    tSet();
    if (pAllocator)
        return pAllocator;
    IAllocator* pNew = new (&g_DefaultAllocator) DefaultAllocator;
    g_pAllocator = pNew;
    return pNew;
}

// A message that is one oneof: a message, a fixed 32-bit number or a string.
class Object_141189EE0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline bool has_field3() const { return _oneof_case_[0] == 3; }
    inline const ::google::protobuf::string& field3() const {
      if (has_field3()) {
        return *value_.field3_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field3() {
      if (!has_field3()) {
        clear_value();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocatorAfter([this] { set_has_field3(); })->Allocate(sizeof(::google::protobuf::string), 16);
        value_.field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return value_.field3_;
    }

    Object_141189EE0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _oneof_case_[0] = 2; }
    inline void set_has_field3() { _oneof_case_[0] = 3; }
    inline void clear_value() { sub_0000000141189DB0(reinterpret_cast<Message_141189CB0*>(this)); }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    mutable int _cached_size_;
    union ValueUnion {
      void* field1_;
      ::google::protobuf::uint32 field2_;
      ::google::protobuf::string* field3_;
    } value_;                                       // 0x18
    ::google::protobuf::uint32 _oneof_case_[1];     // 0x20
};

// 0x0000000141189EE0
bool Object_141189EE0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional message field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118DE90(input, reinterpret_cast<Helper_0000000140C60AA0*>(sub_00000001411712F0(reinterpret_cast<Message_141189CB0*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(21)) goto parse_field2;
        break;
      }

      // optional fixed32 field2 = 2;
      case 2: {
        if (tag == 21) {
         parse_field2:
          clear_value();
          DO_(sub_0000000140753F60(input, &value_.field2_));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional string field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field3()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field3(), ::google::protobuf::internal::WireFormat::PARSE, "field3"));
        } else {
          goto handle_unusual;
        }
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
              input, tag, mutable_unknown_fields()));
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
