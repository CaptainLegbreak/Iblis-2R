// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"


// the message whose vtable at slot 0 has 0x0000000140819980 (its deleting destructor)
class Object_140819980 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field501() const { return *field501_; }
    inline ::google::protobuf::string* mutable_field501() {
      set_has_field501();
      if (field501_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field501_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field501_;
    }
    inline const ::google::protobuf::string& field601() const { return *field601_; }
    inline ::google::protobuf::string* mutable_field601() {
      set_has_field601();
      if (field601_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field601_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field601_;
    }

    Object_140819980();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field100() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field150() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field200() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field201() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field301() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field401() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field501() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field601() { _has_bits_[0] |= 0x00000080u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field100_;
    bool field150_;
    bool field200_;
    bool field201_;
    bool field301_;
    bool field401_;
    ::google::protobuf::string* field501_;
    ::google::protobuf::string* field601_;
};

// 0x0000000140819C20
bool Object_140819980::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool field100 = 100;
      case 100: {
        if (tag == 800) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field100_)));
          set_has_field100();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1200)) goto parse_field150;
        break;
      }

      // optional bool field150 = 150;
      case 150: {
        if (tag == 1200) {
         parse_field150:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field150_)));
          set_has_field150();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1600)) goto parse_field200;
        break;
      }

      // optional bool field200 = 200;
      case 200: {
        if (tag == 1600) {
         parse_field200:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field200_)));
          set_has_field200();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1608)) goto parse_field201;
        break;
      }

      // optional bool field201 = 201;
      case 201: {
        if (tag == 1608) {
         parse_field201:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field201_)));
          set_has_field201();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(2408)) goto parse_field301;
        break;
      }

      // optional bool field301 = 301;
      case 301: {
        if (tag == 2408) {
         parse_field301:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field301_)));
          set_has_field301();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(3208)) goto parse_field401;
        break;
      }

      // optional bool field401 = 401;
      case 401: {
        if (tag == 3208) {
         parse_field401:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field401_)));
          set_has_field401();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(4010)) goto parse_field501;
        break;
      }

      // optional string field501 = 501;
      case 501: {
        if (tag == 4010) {
         parse_field501:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field501()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field501(), ::google::protobuf::internal::WireFormat::PARSE, "field501"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(4810)) goto parse_field601;
        break;
      }

      // optional string field601 = 601;
      case 601: {
        if (tag == 4810) {
         parse_field601:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field601()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field601(), ::google::protobuf::internal::WireFormat::PARSE, "field601"));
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
