<?php


/**
 * OaGlo
 */
class OaGlo extends OpenAuto {

	// Constances

	const PIN = 'oaglo';		// programme identification name

	// Properties

	// Constructor

	public function __construct() {
		parent::__construct();
		$this->ini = $this->presets(self::PIN);
		global $language;
		$this->lc = $language->language;
	}

	// Methods

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
		// hide content translation links on each node
		variable_set('i18n_hide_translation_links', 1);
	}

	/**
	 *	fired on profile setup process
	 */
	public function setupper() {
		$this->configs_globalizer();
		$this->types_globalizer();
		$this->blocks_globalizer();
		$this->vars_globalizer();
		$this->views_globalizer();
		$this->init_lang_fields();
		locale_system_update(array(self::PIN));
	}

	public function views_globalizer() {
		$oavis = new OaVis();
		$oanod = new OaNod();
		$_types = $oanod->types();
		$labels = $oanod->ini['labels']['_types'];
		$_labels = $oavis->ini['labels']['_views'];
		$excepts = array(
			'general',
		#	'urgency',
		);
	
		foreach ($_types as $_type) {
			if (in_array($_type, $excepts)) {
				continue;
			}
			$node_type = node_type_load($_type);
			if (!$node_type) {
				continue;
			}
			$default = isset($_labels[$_type]) ? $_labels[$_type] : $labels[$_type];
			foreach ($this->langs as $lc) {
				$translation = isset($this->ini['types'][$_type][$lc]) ? $this->ini['types'][$_type][$lc] : null;
				if (!$translation && $lc == 'en') {
					$translation = ucfirst($_type);
				}
				if (!$translation) {
					continue;
				}
				i18n_string_translation_update("views:$_type:default:title", $translation, $lc, $default);
				i18n_string_translation_update("views:$_type:default:use_more_text", 'View ' . ucfirst($this->plur($translation)), $lc, $default . '一覧');
				if (in_array('services', $oanod->ini[$_type]['fields'])) {
					i18n_string_translation_update("views:$_type:block:field:field_data_field_services:field_services:label", 'Services', $lc, '制度区分');
				}
			}
		}
	}

	/**
	 *	Makes the word plural.
	 */
	public function plur($word) {
		$unchangables = array(
			'news',
			'life and formalities',
		);
		$exceptions = array(
			'child' => 'children',
		);
		$handle = strtolower($word);
		if (array_key_exists($handle, $exceptions)) {
			$plur = $exceptions[$handle];
		} else {
			$plur = $word;
			if (!in_array($handle, $unchangables)) {
				$tail = substr($word, -1);
				switch ($tail) {
					case 'y':
						$plur = substr_replace($word, 'ies', -1);
						break;
					case 's':
						$plur .= 'es';
						break;
					default:
						$plur .= 's';
						break;
				}
			}
		}
		return $plur;
	}

	public function configs_globalizer() {
		$slogans = $this->ini['configs']['slogan'];
		foreach ($this->langs as $lc) {
			if ($lc == $this->lang_def) {
				continue;
			}
			if (isset($slogans[$lc])) {
				i18n_variable_set('site_slogan', $slogans[$lc], $lc);
			} else {
				i18n_variable_set('site_slogan', $slogans['en'], $lc);
			}
		}
	}

	public function translate_navlink_title($menu_element) {
		$title = $menu_element['#title'];
		$props = $this->path2props($menu_element['#href']);
		$type = $props[0];
		switch ($type) {
			case 'node':
				$nid = $this->path2id($menu_element['#href']);
				$title = $this->fall_node_title($nid, $this->lc);
				break;
			case 'taxonomy':
				$tid = $this->path2id($menu_element['#href']);
				$title = $this->fall_term_name($tid, $this->lc);
				break;
			default:
				break;
		}
		return $title;
	}

	/**
	 *
	 */
	public function g11n_navlink($menu_element) {
		$title = $menu_element['#title'];
		$href = '/';
		$uri = $menu_element['#href'];
		$lang = $this->lc;
		$falls = $this->fallbacks($lang);
		array_unshift($falls, $lang);
		$props = $this->path2props($uri);
		$id = $this->path2id($uri);
		$entity = isset($menu_element['entity']) ? $menu_element['entity'] : $props[0];
		switch ($entity) {
			case 'node':
				$translations = translation_node_get_translations($id);
				foreach ($falls as $fall) {
					if (isset($translations[$fall])) {
						$title = $translations[$fall]->title;
						$path = 'node/' . $translations[$fall]->nid; 
						$href .= $fall . $this->winker($path, $fall);
						break;
					}
				}
				break;
			case 'taxonomy':
				$term = taxonomy_term_load($id);
				foreach ($falls as $fall) {
					$ted = i18n_taxonomy_term_name($term, $fall);
					if ($ted != $term->name) {
						$title = $ted;
						$href .= $fall . $this->winker($uri);
						break;
					}
				}
				break;
			case 'view':
				$node_type = node_type_load($uri);
				foreach ($falls as $fall) {
					$ted = i18n_string_translate("node:type:$uri:name", $node_type->name, array('langcode' => $fall));
					if ($ted != $node_type->name) {
						$title = $ted;
						$href .= $fall . $this->winker($uri);
						break;
					}
				}
				break;
			case 'home':
#				$title = $menu_element['#title'];
				$href .= $this->lc;
				break;
			default:
				break;
		}
		return array('title' => $title, 'href' => $href);
	}

	/**
	 *	String translation fallback
	 */
	public function str_fallback($tee, $ted, $lang) {
	}

	/**
	 *
	 */
	public function fall_node_title($nid, $lang) {
		$teds = translation_node_get_translations($nid);
		$falls = $this->fallbacks($lang);
		array_unshift($falls, $lang);
		foreach ($falls as $fall) {
			if (isset($teds[$fall])) {
				$ted = $teds[$fall]->title;
				break;
			}
		}
		return $ted;
	}

	/**
	 *
	 */
	public function fall_term_name($tid, $lang) {
		$term = taxonomy_term_load($tid);
		$ted = i18n_taxonomy_term_name($term, $this->lang_def);
		$falls = $this->fallbacks($lang);
		array_unshift($falls, $lang);
		foreach ($falls as $fall) {
			$_ted = i18n_taxonomy_term_name($term, $fall);
			if ($ted != $_ted) {
				$ted = $_ted;
				break;
			}
		}
		return $ted;
	}

	/**
	 *	@return	(array)	Language codes ordered in basic fallbacking.
	 */
	public function fallback_langs() {
		$fallbacks[0] = $this->lang_def;
		if ($this->lang_def != $this->lang_sys) {
			$fallbacks[] = $this->lang_sys;
		}
		return array_reverse($fallbacks);
	}

	/**
	 *	@return (array)	Language codes which belongs same language group, except itself.
	 */
	public function lang_challengers($langcode) {
		$groupees = array();
		$langs = $this->langs;
		$dash = strpos($langcode, '-');
		$gr = $dash >= 1 ? substr($langcode, 0, $dash) : $langcode;
		foreach ($langs as $lang) {
			if ($lang == $langcode) {
				continue;
			}
			$_dash = strpos($lang, '-');
			$_gr = $dash >= 1 ? substr($lang, 0, $dash) : $lang;
			if ($gr == $_gr) {
				$groupees[] = $lang;
			}
		}
		return $groupees;
	}

	/**
	 *	@return (array)	Fallback language codes for the language.
	 */
	public function fallbacks($langcode) {
		return array_merge($this->lang_challengers($langcode), $this->fallback_langs());
	}

	/**
	 *	Finds default string and returns translation.
	 */
	public function g11n_string($name) {
	}

	/**
	 *	@return (array)	Blocks to be globalized.
	 */
	public function g11n_blocks() {
		$oavis = new OaVis();
		$g_blocks = array();
		$excludes = array(		// no need to be translated
			"locale:language",
		);
		$p_blocks = $oavis->blocks;
		$g_blocks = array_diff($p_blocks, $excludes);
/*
		$exclusives = $oavis->ini['blocks'];
		$navs = $this->presets('oanav')['menus'];
		$p_modules = $this->modules;
		if (module_exists('oavis')) {
			foreach ($exclusives as $block) {
				$g_blocks[] = array('oavis', $block);
			}
		}
		if (module_exists('oanav')) {
			foreach ($navs as $nav) {
				$g_blocks[] = array('menu', $nav);
			}
		}
		foreach ($p_modules as $p_module) {
			if (!module_exists($p_module)) {
				continue;
			}
			$ini = $this->presets($p_module);
			$m_blocks = isset($ini['moduler_blocks']) ? $ini['moduler_blocks'] : array();
			foreach ($m_blocks as $module => $blocks) {
				foreach ($blocks as $block) {
					if (in_array("$module:$block", $excludes)) {
						continue;
					}
					$g_blocks[] = array($module, $block);
				}
			}
		}
*/
		return $g_blocks;
	}

	/**
	 *	fired by setup
	 */
	public function vars_globalizer() {
		// Get the language variable controller.
		$controller = variable_realm_controller('language');
		// The list of translatable variables.
		$translatable_variables = $controller->getEnabledVariables();
		// The list of variables that could be translated.
		$available_variables = $controller->getAvailableVariables();
		
		foreach ($available_variables as $name) {
			if (strpos($name, 'oa_') === 0) {
				$translatable_variables[] = $name;
			}
		}
		// Save the updated list of translatable variables.
		$controller->setRealmVariable('list', array_unique($translatable_variables));
	}

	/**
	 *	fired by setup
	 */
	public function types_globalizer() {
		$oanod = new OaNod();
		$_types = node_type_get_types();		// available node types
		$types = $oanod->types();
		foreach ($types as $type) {
			if (!array_key_exists($type, $_types)) {
				continue;
			}
			$name = "node:type:$type:name";
			$teds = isset($this->ini['types'][$type]) ? $this->ini['types'][$type] : array();
			if (!isset($teds['en'])) {
				$teds['en'] = ucfirst($type);
			}
			foreach ($teds as $lc => $ted) {
				i18n_string_translation_update($name, $ted, $lc);
			}
		}
	}

	/**
	 *	fired by oanod
	 */
	public function nodes_globalizer() {
		$oanod = new OaNod();
		$nod_ini = $oanod->ini;
		$nodes = isset($nod_ini['nodes']) ? $nod_ini['nodes'] : array();
		foreach ($nodes as $nice => $type) {
			$path = drupal_lookup_path('source', "$type/$nice");
			$tnid = $this->path2id($path);
			if (!$tnid) {
				continue;
			}
			$tnode = node_load($tnid);
			$tnode->tnid = $tnid;
			node_save($tnode);
			$args = array(
				'type_nice' => $type,
				'node_nice' => $nice,
			);
			if (isset($nod_ini[$nice])) {
				$args += $nod_ini[$nice];		// add field value
			}
			if (array_key_exists($type, $nod_ini['primals'])) {
				if (isset($args['fields'])) {
					$args['fields'] += $nod_ini['primals'][$type];
				} else {
					$args['fields'] = $nod_ini['primals'][$type];
				}
			}
			$g11ns = isset($this->ini['nodes'][$nice]) ? $this->ini['nodes'][$nice] : array();
			foreach ($g11ns as $lang => $title) {
				if ($lang == $this->lang_def) {
					continue;
				}
				$args['title'] = $title == '[dum]' ? $this->ini['dummies']['node_title'][$lang] . " ($nice)" : $title;
				$args['lang'] = $lang;
				$args['promote'] = $tnode->promote;
				$node = $oanod->objectify($args, $tnid);
				node_save($node);
			}
		}
	}

	/**
	 *	Translates string alternatively with fallback if need.
	 */
	public function string_fallback($name, $default) {
		$translation = i18n_string_translate($name, $default);
		if ($translation != $default || $this->lc == $this->lang_def) {
			return $translation;
		}
		$fbs = $this->fallbacks($this->lc);
		foreach ($fbs as $lc) {
			$translation = i18n_string_translate($name, $default, array('langcode' => $lc));
			if ($translation != $default) {
				break;
			}
		}
		return $translation;
	}

	public function blocks_globalizer() {
		$oavis = new OaVis();
		$g_blocks = $this->g11n_blocks();
		$g_titles = $this->ini['blocks'];
		$titles = $oavis->subjects();
		foreach ($g_blocks as $key) {
		#	$key = implode(':', $block_props);
			if (!isset($g_titles[$key])) {
				continue;
			}
			i18n_string_update("blocks:$key:title", $titles[$key]);
			foreach ($g_titles[$key] as $lc => $g_title) {
				i18n_string_translation_update("blocks:$key:title", $g_title, $lc);
			}
		}
	}

	/**
	 *	Refines core fields settings.
	 */
	public function init_lang_fields() {
		$oanod = new OaNod();
	#	$instance_infos = array();
#		$ini = $oanod->ini;
		$node_types = $oanod->types();
		foreach ($node_types as $node_type) {
			$settings = field_bundle_settings('node', $node_type);
			$settings['extra_fields']['display']['language']['teaser'] = array(
				'weight' => 10,
				'visible' => 0,
			);
			field_bundle_settings('node', $node_type, $settings);
/*
			// get existings
			$instance_info = field_info_instance('node', 'language', $node_type);
		#	if ($instance_info) {
				// refine values
				$instance_info['display']['teaser']['type'] = 'hidden';
				field_update_instance($instance_info);
		#	}
*/
		}
	}

	/**
	 *	Returns available langcode to translate CC strings.
	 *
	public function cc_lc($langcode, $handle) {
		$lc = 'en';
		if ($langcode != 'en') {
			$lc = isset($this->ini['formats']['cc'][$langcode]) && isset($this->ini['settings'][$handle][$langcode]) ? $langcode : 'en';
		}
		return $lc;
	}*/

}
