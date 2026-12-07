#include <napi.h>

#include "decoder.h"
#include "encoder.h"

using namespace Napi;

Value Pack(const CallbackInfo &args)
{
	const Env env(args.Env());
	Encoder encoder(env);

	const Symbol packCustom(args[1].IsSymbol()
								? args[1].As<Symbol>()
								: Symbol::New(env, "erlpack.pack.custom"));

	Value value(args[0]);
	if (value.IsObject())
	{
		Object object(value.ToObject());
		if (object.HasOwnProperty(packCustom))
		{
			value = value.ToObject().Get(packCustom).As<Function>().Call({});
		}
	}

	const int ret(encoder.pack(value, packCustom));

	if (ret != 0)
	{
		if (!env.IsExceptionPending())
		{
			Error::New(env, ret == -1 ? "Out of memory." : "Unknown error.")
				.ThrowAsJavaScriptException();
		}
		return env.Undefined();
	}

	return encoder.releaseAsBuffer();
}

Value Unpack(const CallbackInfo &args)
{
	const Env env(args.Env());
	const Value data(args[0]);

	if (!data.IsBuffer() && !data.IsTypedArray())
	{
		TypeError::New(env, "Data must be a Buffer or a typed array.")
			.ThrowAsJavaScriptException();
		return env.Undefined();
	}

	if (data.IsTypedArray())
	{
		const auto type(data.As<TypedArray>().TypedArrayType());
		if (type != napi_uint8_array && type != napi_uint8_clamped_array)
		{
			TypeError::New(env, "Data must be a Buffer, Uint8Array, or Uint8ClampedArray.")
				.ThrowAsJavaScriptException();
			return env.Undefined();
		}
	}

	TypedArrayOf<uint8_t> contents(data.As<TypedArrayOf<uint8_t>>());

	if (contents.ByteLength() == 0)
	{
		Error::New(env, "Zero length buffer.").ThrowAsJavaScriptException();
		return env.Undefined();
	}

	Decoder decoder(env, contents,
					args[1].IsBoolean() ? args[1].ToBoolean() : false);
	return decoder.unpack();
}

Object Init(Env env, Object exports)
{
	exports.Set("pack", Function::New(env, Pack, "pack"));
	exports.Set("unpack", Function::New(env, Unpack, "unpack"));
	return exports;
}

NODE_API_MODULE(NODE_GYP_MODULE_NAME, Init);
