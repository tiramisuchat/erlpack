import { createRequire } from 'node:module';
import { writeFile } from 'node:fs/promises';
import { relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const require = createRequire(import.meta.url);
const { find } = require('@mapbox/node-pre-gyp');

const rootDir = new URL('../', import.meta.url);
const binaryPath = find(fileURLToPath(new URL('package.json', rootDir)));
const relativePath = relative(fileURLToPath(rootDir), binaryPath).replaceAll('\\', '/');

await writeFile(
	new URL('binding.js', rootDir),
	`module.exports = require(${JSON.stringify(`./${relativePath}`)});\n`
);
