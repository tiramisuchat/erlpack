<div align="center">

# @tiramisuchat/erlpack

**A encoder and decoder utility.**

[![GitHub](https://img.shields.io/github/license/tiramisuchat/erlpack)](https://github.com/tiramisuchat/erlpack/blob/main/LICENSE.md)
[![npm bundle size](https://img.shields.io/bundlephobia/min/@tiramisuchat/erlpack?logo=webpack&style=flat-square)](https://bundlephobia.com/result?p=@tiramisuchat/erlpack)
[![npm](https://img.shields.io/npm/v/@tiramisuchat/erlpack?color=crimson&logo=npm&style=flat-square)](https://www.npmjs.com/package/@tiramisuchat/erlpack)

</div>

**Table of Contents**

-   [@tiramisuchat/erlpack](#tiramisuchaterlpack)
    -   [Description](#description)
    -   [Features](#features)
    -   [Installation](#installation)
    -   [Usage](#usage)
        -   [Basic Usage](#basic-usage)
    -   [API Documentation](#api-documentation)

## Description

Erlpack is a fast encoder and decoder for the Erlang Term Format (version 131) for JavaScript.

## Features

-   Written in TypeScript
-   Offers CommonJS, ESM bundles
-   Fully tested
-   Powered by C++

## Installation

```sh
yarn add @tiramisuchat/erlpack
# npm install @tiramisuchat/erlpack
# pnpm add @tiramisuchat/erlpack
```

> bun 1.4+ blocks native build scripts by default. the published tarball includes a prebuilt binary for the publishing platform, if no prebuilt binary is available for yours, run `bun pm trust @tiramisuchat/erlpack` to allow the addon to build.

## Usage

**Note:** While this section uses `require`, the imports match 1:1 with ESM imports. For example `const { pack } = require('@tiramisuchat/erlpack')` equals `import { pack } from '@tiramisuchat/erlpack'`.

**Note:** When using ESM syntax you can also default-import `pack` function: `import pack from '@tiramisuchat/erlpack'`.

### Basic Usage

```ts
const { pack, unpack } = require('@tiramisuchat/erlpack');
const packed = pack('Hello, World!');

console.log(unpack(packed));
```

---

## API Documentation

For the full API documentation please refer to the TypeDoc generated [documentation](https://yukikaze-bot.github.io/erlpack).
