import { writeFile } from 'node:fs/promises';

const rootDir = new URL('../', import.meta.url);

await writeFile(
	new URL('dist/index.mjs', rootDir),
	`import { createRequire } from 'module';

const require = createRequire(import.meta.url);
const mod = require('./index.js');

export default mod.default ?? mod;
export const pack = mod.pack;
export const unpack = mod.unpack;
`
);
