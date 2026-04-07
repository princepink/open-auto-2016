<?php
/**
 *	@file	Moduler Protocol Interface
 *	Defines functions accessed widely among modules of OpenAuto project.
 */

function oa_path2id($path) {
	$props = oa_path2props($path);
	$rev_props = array_reverse($props);
	return (int) array_shift($rev_props);
}

function oa_path2props($path) {
	return explode('/', $path);
}

/**
 *
 */
function _oa_get_assets($dir = __DIR__) {
	$assets = array();
	$_assets = scandir($dir);
	foreach ($_assets as $_asset) {
		if (strpos($_asset, '.') === 0) {
			continue;
		}
		$xtn = pathinfo($_asset, PATHINFO_EXTENSION);
		if ($xtn) {
			$assets['files'][] = array($_asset, $xtn);
		} else {
			$assets['dirs'][] = $_asset;
		}
	}
	return $assets;
}

/**
 *
 */
function _oa_props($dir = __DIR__) {
	$props = array('dir' => $dir);
	$assets = _oa_get_assets($dir);
	if (isset($assets['files'])) {
		foreach ($assets['files'] as $file) {
			switch ($file[1]) {
				case 'info':
					$props['module'] = basename($file[0], '.info');
					break;
			}
		}
	}
	return (object) $props;
}

/**
 * returns node types that OpenAuto installed.
 */
function _oa_ontypes() {
	$oatypes = array();
	$all_types = node_type_get_types();
	foreach ($all_types as $type) {
		// define as the names originally installed.
		if ($type->base == 'oanod') {
			$oatypes[] = $type->orig_type;
		}
	}
	return $oatypes;
}

/**
 *
 */
function _oa_get_ini($dir, $key = null) {
	$ini = false;
#	$base = basename($dir) == 'package' ? 'oabas' : basename($dir);
	$mod = _oa_props($dir)->module;
	$file = $dir . '/' . $mod . '.ini';
	if (file_exists($file)) {
		$ini = parse_ini_file($file, true);		// process_sections TRUE, since v.0.2.20
	}
	if (!$ini) {
		return;
	}
	if (!$key) {
		return $ini;
	} elseif (!empty($ini[$key])) {
		return $ini[$key];
	}
}

function _oa_dir() {
	return __DIR__;
}
