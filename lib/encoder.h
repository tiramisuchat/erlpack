#pragma once

#include <napi.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <limits>
#include "../cpp/encoder.h"

using namespace Napi;

class Encoder
{
	static constexpr size_t DEFAULT_RECURSE_LIMIT = 256;
	static constexpr size_t INITIAL_BUFFER_SIZE = 2048;
	static constexpr double MAX_SAFE_INTEGER = 9007199254740991.0;

public:
	Encoder(Env env) : env(env)
	{
		pk.buf = new char[INITIAL_BUFFER_SIZE];
		pk.length = 0;
		pk.allocated_size = INITIAL_BUFFER_SIZE;

		int ret(erlpack_append_version(&pk));
		if (ret == -1)
		{
			Error::New(env, "Unable to allocate large buffer for encoding.")
				.ThrowAsJavaScriptException();
		}
	}

	Object releaseAsBuffer()
	{
		if (pk.buf == nullptr)
		{
			return Object::New(env);
		}
		auto buffer(Buffer<char>::New(env, pk.length));
		memcpy(buffer.Data(), pk.buf, pk.length);
		pk.length = 0;
		erlpack_append_version(&pk);
		return buffer;
	}

	~Encoder()
	{
		delete[] pk.buf;

		pk.buf = nullptr;
		pk.length = 0;
		pk.allocated_size = 0;
	}

	int pack(Value value, Symbol packCustom,
			 const int nestLimit = DEFAULT_RECURSE_LIMIT)
	{
		if (nestLimit < 0)
		{
			Error::New(env, "Reached recursion limit").ThrowAsJavaScriptException();
			return -1;
		}

		if (value.IsBigInt())
		{
			bool lossless;
			const int64_t bigint(value.As<BigInt>().Int64Value(&lossless));
			if (!lossless)
			{
				Error::New(env, "BigInt is out of range for ETF encoding.")
					.ThrowAsJavaScriptException();
				return -1;
			}
			return erlpack_append_long_long(&pk, bigint);
		}
		else if (value.IsNumber())
		{
			double number(value.As<Number>().DoubleValue());

			if (std::fmod(number, 1) == 0)
			{
				if (number >= 0 && number <= UCHAR_MAX)
				{
					return erlpack_append_small_integer(&pk, (unsigned char)number);
				}
				else if (number >= INT32_MIN && number <= INT32_MAX)
				{
					return erlpack_append_integer(&pk, number);
				}
				else if (number >= -MAX_SAFE_INTEGER && number <= MAX_SAFE_INTEGER)
				{
					return erlpack_append_long_long(&pk,
													(long long)number);
				}
				else
				{
					return erlpack_append_double(&pk, number);
				}
			}
			else
			{
				return erlpack_append_double(&pk, number);
			}
		}
		else if (value.IsNull() || value.IsUndefined())
		{
			return erlpack_append_nil(&pk);
		}
		else if (value.IsBoolean())
		{
			return value.ToBoolean() ? erlpack_append_true(&pk)
									 : erlpack_append_false(&pk);
		}
		else if (value.IsString())
		{
			const std::string string(value.ToString().Utf8Value());
			return erlpack_append_binary(&pk, string.c_str(), string.length());
		}
		else if (value.IsArray())
		{
			auto array(value.As<Array>());
			const uint32_t length(array.Length());

			if (length == 0)
			{
				return erlpack_append_nil_ext(&pk);
			}
			else
			{
				if (length >= std::numeric_limits<uint32_t>::max())
				{
					Error::New(env, "List is too large.").ThrowAsJavaScriptException();
					return -1;
				}

				const int ret(erlpack_append_list_header(&pk, length));
				if (ret != 0)
				{
					return ret;
				}

				for (uint32_t k = 0; k < length; ++k)
				{
					auto v(array.Get(k));
					if (v.IsObject())
					{
						Object object(v.ToObject());
						if (object.HasOwnProperty(packCustom))
						{
							v = v.ToObject().Get(packCustom).As<Function>().Call({});
						}
					}

					const int ret(pack(v, packCustom, nestLimit - 1));
					if (ret != 0)
					{
						return ret;
					}
				}

				return erlpack_append_nil_ext(&pk);
			}
		}
		else if (value.IsObject())
		{
			const auto object(value.ToObject());
			const auto properties(object.GetPropertyNames());

			const uint32_t len(properties.Length());
			if (len >= std::numeric_limits<uint32_t>::max())
			{
				Error::New(env, "Dictionary has too many properties.")
					.ThrowAsJavaScriptException();
				return -1;
			}

			int ret(erlpack_append_map_header(&pk, len));
			if (ret != 0)
			{
				return ret;
			}

			for (uint32_t i = 0; i < len; ++i)
			{
				auto k(properties.Get(i));

				const std::string kStr(k.ToString());
				const bool isNumericKey(!kStr.empty() &&
										std::all_of(kStr.begin(), kStr.end(),
													[](unsigned char c)
													{ return std::isdigit(c) != 0; }));
				if (k.IsNumber() || isNumericKey)
				{
					k = k.ToNumber();
				}
				else
				{
					k = k.ToString();
				}

				const int kRet(pack(k, packCustom, nestLimit - 1));
				if (kRet != 0)
				{
					return kRet;
				}

				auto v(object.Get(k));

				if (v.IsObject())
				{
					Object object(v.ToObject());
					if (object.HasOwnProperty(packCustom))
					{
						v = v.ToObject().Get(packCustom).As<Function>().Call({});
					}
				}

				const int vRet(pack(v, packCustom, nestLimit - 1));
				if (vRet != 0)
				{
					return vRet;
				}
			}
		}
		else
		{
			Error::New(env, "Unsupported type for ETF encoding.")
				.ThrowAsJavaScriptException();
			return -1;
		}

		return 0;
	}

private:
	const Env env;
	erlpack_buffer pk;
};
