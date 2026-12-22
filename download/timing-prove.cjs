#!/usr/bin/env node
'use strict';

// Run only the trusted sibling distribution. User arguments never enter the code string.
const file = require('node:path').join(__dirname, 'Timing-prove.html');
try {
  const parts = require('node:fs').readFileSync(file, 'utf8').split(/^\/\/tcl-boot\r?$/m);
  if (parts.length !== 3 || !parts[1].includes('__TCL_RUNTIME__.runCli('))
    throw new Error('Invalid OneFile CLI bootstrap');
  process.argv[1] = file;
  require('node:vm').compileFunction(parts[1], ['require'], {filename:file})(require);
} catch (error) {
  console.error('Cannot run '+file+' · '+error.message);
  process.exitCode = 2;
}
