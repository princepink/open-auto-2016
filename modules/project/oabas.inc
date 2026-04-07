<?php

/**
 *	OpenAuto
 *	Defines the project-wide accesibles.
 */
class OpenAuto {

	// Constances

	const PIN = 'oabas';		// programme identification name

	// Properties

	public $lang_sys = 'en';

	// Constructor

	public function __construct() {
		$this->basis = $this->presets(self::PIN);
		$this->modules = $this->_modules();
		$this->themes = $this->_themes();
		$this->lang_def = language_default('language');
		$languages = locale_language_list();		// enabled languages
		$this->langs = array_keys($languages);
	}

	// Methods

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
		$this->_directories();
		$this->_visage_default();
		$this->_ini_settings();
	}

	/**
	 *	fired on profile setup process
	 */
	public function setupper() {
		// set site slogan
		variable_set('site_slogan', $this->dum($this->basis['labels']['_settings']['site_slogan']));

		// make search box available for every visitor
		if (module_exists('search')) {
			user_role_grant_permissions(DRUPAL_AUTHENTICATED_RID, array('search content'));
			user_role_grant_permissions(DRUPAL_ANONYMOUS_RID, array('search content'));
		}
	}

	protected function _ini_settings() {
#		variable_set('oa_cc_code', $this->basis['formats']['cc']);
	}

	/**
	 *	detects and defines project modules.
	 */
	protected function _modules() {
		$mods = array();
		$pros = $this->dirassets();
		if (!empty($pros['files'])) {
			foreach ($pros['files'] as $infos) {
				if ($infos['extension'] == 'info') {
					$mods[] = $infos['filename'];
				}
			}
		}
		$modules = isset($pros['folders']) ? array_merge($mods, $pros['folders']) : $mods;
		return $modules;
	}

	/**
	 *	defines project themes for front-side.
	 */
	protected function _themes() {
		$excludes = array('base');
		$all_fronts = $this->basis['themes']['fronts'];
		$themes = array_diff_key($all_fronts, array_flip($excludes));
		return $themes;
	}

	public function dum($string, $lang = null) {
		$format = $this->basis['formats']['dummy'];
		$phrase = sprintf($format, $string);
		return $phrase;
	}

	public function dirassets($dir = __DIR__) {
		$assets = array();
		$_assets = scandir($dir);
		foreach ($_assets as $_asset) {
			if (strpos($_asset, '.') === 0) {
				continue;
			}
			if (strpos($_asset, '.') === false) {
				$assets['folders'][] = $_asset;
			} else {
				$assets['files'][] = pathinfo($_asset);
			}
		}
		$fc = count($assets['files']);
		for ($i = 0; $i < $fc; $i++) {
			$assets['files'][$i]['dirname'] = $dir;
		}
		return $assets;
	}

	public function presets($module) {
		$ini = false;
		$modulr = '/' . $module;
		$ini_file = $this->_chkini($modulr);
		if ($ini_file) {
			$ini = parse_ini_file($ini_file, true);
		#	$ini = is_array($_ini) ? (object) $_ini : false;
		}
		return $ini;
	}

	public function path2id($path) {
		$props = $this->path2props($path);
		$id = is_numeric(end($props)) ? (int) end($props) : 0;
		return $id;
	}

	public function path2props($path) {
		return explode('/', $path);
	}

	public function alias2nice($alias) {
		$_alias = explode('/', $alias);
		$_rev = array_reverse($_alias);
		return array_shift($_rev);
	}

	public function alias2id($alias) {
		$path = drupal_lookup_path('source', $alias);
		return $this->path2id($path);
	}

	public function alias2nid($alias) {
		$nid = null;
		$node = $this->alias2node($alias);
		if (is_object($node)) {
			$nid = $node->nid;
		}
		return $nid;
	}

	public function alias2node($alias) {
		$path = drupal_lookup_path('source', $alias);
		$node = menu_get_object('node', 1, $path);
		// lang fallback
		if ($this->do_trans()) {
			global $language;
			$oaglo = new OaGlo();
			$fallbacks = $oaglo->fallbacks($language->language);
			foreach ($fallbacks as $fb_lang) {
				$path = drupal_lookup_path('source', $alias, $fb_lang);
				if (!empty($path)) {
					$node = menu_get_object('node', 1, $path);
					break;
				}
			} 
		}
		return $node;
	}

	/**
	 *	Makes stable URI.
	 */
	public function winker($path, $lang = null) {
		$uri = $path == '/' ? '' : '/';
		$alias = drupal_lookup_path('alias', $path, $lang);
		$uri .= $alias ? $alias : $path;
		return $uri;
	}

	/**
	 *	@return	$links	(object)
	 *
	public function navlinks($elements) {
		global $language;
		$lang = $language->language;		// active language
		$translate = module_exists('oaglo') && $lang != $this->lang_def ? true : false;
		foreach ($elements as $key => $element) {
			if (!is_int($key) || !is_array($element)) {		// clean elements up
				continue;
			}
			$path = $element['#href'];
			$ttl = $element['#title'];
			$uri = '/';
			$props = $this->path2props($path);
			$type = $props[0];
			$translated = false;
			if ($translate) {
				switch ($type) {
					case 'node':
						$link_obj = _oaglo_trans_node_link($path, $lang);
						if (empty($link_obj)) {
							break;
						}
						$path = $link_obj->path;
						$ttl = $link_obj->title;
						$translated = true;
						break;
					case 'taxonomy':
						$props[] = 'name';
						$_lang = $lang;
#						$tr_obj = i18n_string_get_string($props);
						$tr_objs = i18n_string_translation_search($props, $this->langs);
						$tr_obj = array_shift($tr_objs);
						$tr_ttls = isset($tr_obj->translations) ? $tr_obj->translations : array();
						if (!array_key_exists($lang, $tr_ttls)) {
							$lang_candies = array_keys($tr_ttls);
							$_lang = _oaglo_lang_fallback($lang, $lang_candies);
						}
						$ttl = isset($tr_ttls[$_lang]) && !empty($tr_ttls[$_lang]) ? $tr_ttls[$_lang] : $ttl;
						$translated = true;
						break;
				}
			}
			$uri .= $translated ? $lang . '/' : '';
			$alias = drupal_lookup_path('alias', $path, $lang);
			$uri .= empty($alias) ? $path : $alias;
			$links[] = (object) array(
				'uri' => $uri,
				'title' => $ttl,
			);
		}
		return $links;
	}*/

	/**
	 *	Paths for the project front styles.
	 */
	public function stylists() {
		$stylists = array();
		$fronts = $this->basis['themes']['fronts'];
		$theme_infos = system_get_info('theme');
		// set weights
		foreach ($fronts as $key => $_theme) {
			switch ($key) {
				case 'base':
					$w = 1000;
					break;
				case 'classic':
					$w = 10000;
					break;
				case 'advanced':
					$w = 20000;
					break;
				default:
					$w = 1;
					break;
			}
			$sheets = isset($theme_infos[$_theme]['stylesheets']) ? $theme_infos[$_theme]['stylesheets'] : array();
			foreach ($sheets as $media => $paths) {
				foreach ($paths as $path) {
					$stylists[] = array(
						'path' => $path,
						'weight' => $w * 0.1,
					);
					$w++;
				}
			}
		}
		return $stylists;
	}

	/**
	 *	Assigns each blocks in requied regions.
	 */
	public function regionalizer() {
		$_themes = $this->basis['themes'];
		$themes = array_merge(array_values($_themes['fronts']), array_values($_themes['admins']));
		foreach ($themes as $theme) {
			if (!isset($this->basis[$theme])) {
				continue;
			}
			$_regions = $this->basis[$theme];
			foreach ($_regions as $region => $_blocks) {
				foreach ($_blocks as $prop) {
					$props = explode(':', $prop);
					$boost = array(
						'module' => $props[0] ? $props[0] : self::PIN,
						'block' => $props[1],
						'theme' => $theme,
						'region' => $region,
						'weight' => isset($props[2]) ? (int) $props[2] : 0,
					);
					$boosters[] = $boost;
				}
			}
		}
		// do
		foreach ($boosters as $args) {
			$this->_block_activator($args);
		}
	}

	/**
	 *	Activates existing block in theme region.
	 */
	protected function _block_activator($args) {
		foreach ($args as $key => $value) {
			${$key} = $value;
		}
		$fields = array(
			'region' => $region == BLOCK_REGION_NONE ? '' : $region,
			'weight' => $weight,
			'status' => 1,
		);
		if ($module == 'views') {
			$block .= '-block';
		#	$fields['pages'] = '';
		}
		$_block = block_load($module, $block);
		drupal_set_message("Activating block $module:$block in $theme.\n");
		db_merge('block')
		->key(array('theme' => $theme, 'delta' => $block, 'module' => $module))
		->fields($fields)
		->execute();
	}

	private function _chkini(&$modulr, $double = false) {
		$chk = __DIR__ . $modulr . '.ini';
		if (file_exists($chk)) {
			return $chk;
		} elseif (!$double) {
			$modulr .= $modulr;
			return $this->_chkini($modulr, true);
		} else {
			return false;
		}
	}

	/**
	 *	Finds default string and returns translation.
	 */
	public function g($name, $default = null) {
		global $language;
#		$default = null;
		$props = explode(':', $name);
		if (!$default) {
			switch ($props[0]) {
				case 'blocks':
					if (isset($props[3]) && $props[3] == 'title') {
						$block = block_load($props[1], $props[2]);
						$default = $block->title;
					}
					break;
			}
		}
		switch ($props[0]) {
			case 'vars':
				$string = variable_get($props[1], $default);
				break;
			default:
				$string = $default;
				break;
		}
		if ($this->do_trans()) {
			$oaglo = new OaGlo();
			$fallbacks = $oaglo->fallbacks($language->language);
			foreach ($fallbacks as $lc) {
				switch ($props[0]) {
					case 'vars':
						$ted = i18n_variable_get($props[1], $lc, $default);
						break;
/*
					case 'fields':
						$ted = $oaglo->ini[$props[0]][$props[1]][$lc];
						break;
*/
					default:
						$ted = i18n_string_translate($name, $default, array('langcode' => $lc));
						break;
				}
				if ($ted != $default) {
					$string = $ted;
					break;
				}
			}
		}
		return $this->sany($string);
	}

	/**
	 *	Saves and returns image file as an object that handlable on the system.
	 *
	 *	@param $file_path must start with 'public://' (means the dir sites/default/files/)
	 */
	public function imagine($file_path) {
		$img = image_load($file_path);
		// reduce object format to save
		$file = array(
			'uid' => 1,
			'filename' => basename($file_path),
			'uri' => $file_path,
			'filemime' => $img->info['mime_type'],
			'filesize' => $img->info['file_size'],
			'status' => 1,		// 0 for temporal, 1 for permanental
		);
		return file_save((object) $file);
	}

	/**
	 *	Prepares project files directories.
	 */
	protected function _directories() {
		$dirs = $this->basis['directories'];
		$pubs = $dirs['public'];
		foreach ($pubs as $pub) {
			drupal_mkdir("public://$pub/");
			$subs = $dirs[$pub];
			foreach ($subs as $sub) {
				drupal_mkdir("public://$pub/$sub/");
			}
		}
/*
		foreach ($dirs as $r_lev => $subs) {
			drupal_mkdir("public://{$r_lev}/");
			foreach ($subs as $sub_dir) {
				drupal_mkdir("public://{$r_lev}/{$sub_dir}/");
			}
		}
*/
	}

	/**
	 *	Save default visage image in public, registers its info to DB, and sets its file ID as a variable.
	 */
	protected function _visage_default() {
		$fid = 0;
		$vd_file = 'noimage.gif';
		$vd_dir = OA_DIR . '/assets/' . $vd_file;
#		$vd_pub_dir = OA_DIR . '/sites/default/files/' . $vd_file;
#		$vd_pub_path = 'public://' . $vd_file;
		$oa_pub_dir = OA_DIR . '/sites/default/files/openauto/images';
		$oa_pub_path = 'public://openauto/images/';
		$vd_pub_dir = $oa_pub_dir . '/' . $vd_file;
		$vd_pub_path = $oa_pub_path . $vd_file;
		if (file_exists($vd_dir)) {
			if (file_exists($vd_pub_dir)) {
				$fid = variable_get('oa_noimage', 0);
			} else {
				file_prepare_directory($oa_pub_path, FILE_CREATE_DIRECTORY);
				$image = file_get_contents($vd_dir);
				$file = file_save_data($image, $vd_pub_path);
				$fid = $file->fid;
			}
		}
		variable_set('oa_noimage', $fid);
	}

	/**
	 *	String sanitizer
	 */
	public function sany($string) {
		// erase white spaces
		$string = trim($string);
		// encode special chars
		$string = check_plain($string);
		// erase breaks
		$string = str_replace(array("\r", "\n"), '', $string);
		return $string;
	}

	/**
	 *	@returns	(bool)	Circumstances might be translated or not.
	 */
	public function do_trans() {
		global $language;
		if (module_exists('oaglo') && module_exists('i18n_string') && $this->lang_def != $language->language) {
			return true;
		} else {
			return false;
		}
	}

	protected function _markup($element, $terminator = true, $burger = false, $declare = false) {
		$oax = new OaXpress();
		return $oax->markup($element, $terminator, $burger, $declare);
	}


//[EOC]
}
