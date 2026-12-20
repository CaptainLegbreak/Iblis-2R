// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

enum Object_14075B6A0_Field3 {
  Object_14075B6A0_Field3_0 = 0,
  Object_14075B6A0_Field3_1 = 1,
  Object_14075B6A0_Field3_2 = 2,
  Object_14075B6A0_Field3_3 = 3,
  Object_14075B6A0_Field3_4 = 4,
  Object_14075B6A0_Field3_5 = 5,
  Object_14075B6A0_Field3_6 = 6,
  Object_14075B6A0_Field3_7 = 7,
  Object_14075B6A0_Field3_8 = 8,
  Object_14075B6A0_Field3_9 = 9
};

inline bool Object_14075B6A0_Field3_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
  }
}

enum Object_14075B6A0_Field4 {
  Object_14075B6A0_Field4_0 = 0,
  Object_14075B6A0_Field4_1 = 1,
  Object_14075B6A0_Field4_2 = 2,
  Object_14075B6A0_Field4_3 = 3,
  Object_14075B6A0_Field4_4 = 4,
  Object_14075B6A0_Field4_5 = 5,
  Object_14075B6A0_Field4_6 = 6,
  Object_14075B6A0_Field4_7 = 7,
  Object_14075B6A0_Field4_8 = 8
};

inline bool Object_14075B6A0_Field4_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      return true;
    default:
      return false;
  }
}

enum Object_14075B6A0_Field5 {
  Object_14075B6A0_Field5_0 = 0,
  Object_14075B6A0_Field5_1 = 1,
  Object_14075B6A0_Field5_2 = 2,
  Object_14075B6A0_Field5_3 = 3,
  Object_14075B6A0_Field5_4 = 4,
  Object_14075B6A0_Field5_5 = 5,
  Object_14075B6A0_Field5_6 = 6,
  Object_14075B6A0_Field5_7 = 7,
  Object_14075B6A0_Field5_8 = 8,
  Object_14075B6A0_Field5_9 = 9,
  Object_14075B6A0_Field5_10 = 10,
  Object_14075B6A0_Field5_11 = 11,
  Object_14075B6A0_Field5_12 = 12
};

inline bool Object_14075B6A0_Field5_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x000000014075B6A0 (its deleting destructor)
class Object_14075B6A0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline void set_field3(Object_14075B6A0_Field3 value) {
      assert(Object_14075B6A0_Field3_IsValid(value));
      set_has_field3();
      field3_ = value;
    }
    inline void set_field4(Object_14075B6A0_Field4 value) {
      assert(Object_14075B6A0_Field4_IsValid(value));
      set_has_field4();
      field4_ = value;
    }
    inline void set_field5(Object_14075B6A0_Field5 value) {
      assert(Object_14075B6A0_Field5_IsValid(value));
      set_has_field5();
      field5_ = value;
    }

    Object_14075B6A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field2_;
    ::google::protobuf::uint32 field1_;
    Object_14075B6A0_Field3 field3_;
    Object_14075B6A0_Field4 field4_;
    Object_14075B6A0_Field5 field5_;
};

// 0x000000014075B8D0
bool Object_14075B6A0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_((sub_0000000140711F50(input, &field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field2(), ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional enum Object_14075B6A0_Field3 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_14075B6A0_Field3_IsValid(value)) {
            set_field3(static_cast< Object_14075B6A0_Field3 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(3, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional enum Object_14075B6A0_Field4 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_14075B6A0_Field4_IsValid(value)) {
            set_field4(static_cast< Object_14075B6A0_Field4 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(4, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional enum Object_14075B6A0_Field5 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_14075B6A0_Field5_IsValid(value)) {
            set_field5(static_cast< Object_14075B6A0_Field5 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(5, value);
          }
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
