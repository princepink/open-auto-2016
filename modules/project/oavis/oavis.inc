<?php

/**
 * OaVis
 */
class OaVis extends OpenAuto {

	// Constances

	const PIN = 'oavis';		// programme identification name

	// Properties

	// Constructor

	public function __construct() {
		parent::__construct();
		$this->ini = $this->presets(self::PIN);
		$this->blocks = $this->_blocks();
	}

	// Methods

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
	}

	/**
	 *	fired on profile setup process
	 */
	public function setupper() {
#		$this->_visages();

		// activate project blocks
		$this->regionalizer();
	}

	/**
	 *	@return (array)	Block titles in language default keyed by $module:$delta to be titled in frontside.
	 */
	public function subjects() {
		$subjects = array();
		$_subjects = $this->ini['subjects'];
		foreach ($_subjects as $_module => $_titles) {
			if ($_module == 'self') {
				$module = self::PIN;
			} else {
				$module = $_module;
			}
			foreach ($_titles as $delta => $_title) {
				$subjects["$module:$delta"] = $_title;
			}
		}
		return $subjects;
	}

	/**
	 *	@return (array)	Blocks $module:$delta for the project.
	 */
	protected function _blocks() {
		$blocks = array();
		$o_blocks = $this->ini['blocks'];
		$blocks = array_map(array($this, '_pinner'), $o_blocks);
/*
		foreach ($o_blocks as $o_block) {
			$blocks[] = self::PIN . ":$o_block";
		}
*/
		if (module_exists('oanav')) {
			$n_blocks = $this->presets('oanav')['menus'];
			foreach ($n_blocks as $menu) {
				$blocks[] = "menu:$menu";
			}
		}
		$m_blocks = $this->ini['moduler_blocks'];
		foreach ($m_blocks as $module => $deltas) {
			foreach ($deltas as $delta) {
				$blocks[] = "$module:$delta";
			}
		}
		return $blocks;
	}

	protected function _pinner($value) {
		return self::PIN . ':' . $value;
	}

	public function x_diver() {
#		$block = block_load('oavis', 'diver');
		$subject = $this->g('blocks:oavis:diver:title');
#		$mu = "<nav id=\"diver\">\n";
		$mu = "<a href=\"#container\">$subject</a>\n";
#		$mu .= "</nav>\n";
		return $mu;
	}

	public function organizer() {
		$nl = "\n";
		$h = 'oa_organization';
		$h_format = '<h2>%1$s</h2>';
		$h_label = t($this->basis['localizees']['settings'][$h]);
		$data = $this->ini['parts']['organizer'];
		$d_format = '<dl class="%2$s">%1$s<dt>%3$s</dt>%1$s<dd>%4$s</dd>%1$s</dl>%1$s';

		$mu = '';
		$mu .= sprintf($h_format, $this->g("vars:$h", $h_label));
		$mu .= $nl;
		foreach ($data as $var) {
			if ($var == $h) {
				continue;
			}
			$class = 'inform';
			$p_class = str_replace('oa_', '', $var);
			$cbm = str_replace('oa', '', $var);
			$class .= ' ' . $p_class;
			$t_format = $this->do_trans() ? $this->presets('oaglo')['formats']['dummy']['en'] : $this->basis['formats']['dummy'];
			$label = $this->do_trans() ? ucfirst($p_class) : $this->basis['labels']['_settings'][$var];
			$label = $this->sany($label);
			$text = sprintf($t_format, $label);
#			$text = $this->g("vars:$var", $this->dum($label));
			if (empty($text)) {
				continue;
			}
			$text = method_exists($this, $cbm) ? $this->$cbm($text) : $text;
			$d_vals = array($nl, $class, $label, $text);
			$mu .= vsprintf($d_format, $d_vals);
		}
		return $mu;
	}

	protected function _address($text) {
#		$format = '<address>%s</address>';
		$mu = $text;
		$path = 'administration/access';
		$access = $this->alias2node($path);
		if (is_object($access)) {
			$a_format = ' <a href="/%s" class="access">%s</a>';
			$path = $access->language != $this->lang_def ? $access->language . '/' . $path : $path;
			$title = $this->sany($access->title);
			$mu .= sprintf($a_format, $path, $title);
		}
		return $mu;
	}

	public function magnifier() {
		global $language;
		$is_cj = false;
		$clc = $language->language;
		$mu = null;
		$form = '<input%s /><label for="%s">%s</label>';
		$prefix = 'txt-';
		$sizes = $this->ini['labels']['_sizes'];
		if ($clc == 'ja' || $clc == 'zh' || strpos($clc, 'zh-') === 0) {		// for Japanese and Chinese using chinese characters
			$is_cj = true;
		}
		$v = -1;
		foreach ($sizes as $size_r => $size_j) {
			$vals[0] = '';
			$attrs = array(
				'type' => 'radio',
				'name' => 'textsize',
			);
			$attrs['id'] = $prefix . $size_r;
			$attrs['value'] = $v++;
			foreach ($attrs as $key => $attr) {
				$vals[0] .= " $key=\"$attr\"";
			}
			if ($size_r == 'm') {
				$vals[0] .= ' checked="checked"';
			}
			$vals[1] = $attrs['id'];
			$vals[2] = $is_cj ? $size_j : strtoupper($size_r);
			$mu .= vsprintf($form, $vals) . "\n";
		}
		return $mu;
	}

	public function blocken($delta) {
		$content = 'No constructions.';
		if (method_exists($this, $delta)) {
#			return 'wii';
#			$module = 
			$content = $this->$delta();
		} else {
			$profile_path = drupal_get_path('profile', 'openauto');
			$inc = $profile_path . "/includes/$delta.php";
			if (!file_exists($inc)) {
				return $content;
			}
			ob_start();
			require_once($inc);
			$content = ob_get_contents();
			ob_end_clean();
		}
		return $content;
	}

	public function brookline($block) {
		$delta = $block->delta;
		$content = 'NOCONSTRUCTIONS';
		if (method_exists($this, $delta)) {
#			return 'wii';
#			$module = 
			$content = $this->$delta();
		} else {
			$profile_path = drupal_get_path('profile', 'openauto');
			$inc = $profile_path . "/includes/$delta.php";
			if (!file_exists($inc)) {
				return $content;
			}
			ob_start();
			require_once($inc);
			$content = ob_get_contents();
			ob_end_clean();
		}
		return $content;
	}

	public function keyvis() {
	#	$keyvis = theme_get_setting('oa_keyvis');
		$mu = '<div class="liner"><span>keyvisual</span></div>' . "\n";
		return $mu;
	}

	public function credit() {
		$presets = $this->basis['oa_credit_type'];
		$options = $this->basis['localizees']['options'];
	#	$def_val = array_keys($presets)[0];
		$val = variable_get('oa_credit_type', $presets['options'][0]);

		if ($val == 'cr') {
#			$formatta = $val;
			$format = $this->basis['formats'][$val];
			$f_vals[0] = $this->sany(variable_get('site_name', 'OpenAuto'));
			$credit = vsprintf($format, $f_vals);
		} else {
			global $language;
			$lc = $language->language;
			$cc_langs = array(
				'zh-hans' => 'zh',
				'zh-hant' => 'zh_TW',
				'pt-br' => 'pt_BR',
			);
			$formatta = 'cc';
		#	$format = $this->basis['formats']['cc'];
			$format = $this->basis['localizees']['formats']['cc'];
			$b_format = ' ' . $this->basis['formats']['cc_badge'];
			$f_vals = $presets[$val];
		#	$f_vals = $presets['options'];
			if ($lc != 'en') {
			#	$suf = 'deed.';
				$uri_suffix = isset($cc_langs[$lc]) ? 'deed.' . $cc_langs[$lc] : 'deed.' . $lc;
				$f_vals['href'] .= $uri_suffix;
			#	$t_vals['@href'] .= $uri_suffix;
			}
			$t_vals = array(
				'@type' => t($options[$val]),
				'@href' => $f_vals['href'],
			#	'@src' => $f_vals['src'],
			);
			$b_vals = array(
				t($this->basis['localizees']['lexicons']['cc_badge']),
				$f_vals['href'],
				$f_vals['src'],
			);
			$credit = t($format, $t_vals) . vsprintf($b_format, $b_vals);
/*
			if ($this->do_trans()) {
				$oaglo = new OaGlo();
				$format = $oaglo->ini['formats']['cc']['en'];
				$f_vals['str'] = $oaglo->ini['settings'][$val]['en'];
			}
*/
		}

		return "<p>$credit</p>\n";
	}

	/**
	 *	Creates emblem setting UI
	 */
	public function solo_image($field_base) {
		$labels = $this->ini['labels'];
		$alive_key = $field_base . '_alive';
		$file_key = $field_base . '_file';
		$fid_key = $field_base . '_fid';
		$alive_fid = variable_get($fid_key);
		$alive_file = $alive_fid ? file_load($alive_fid) : null;

		$mu = '<dl><dt>' . $labels['_fields'][$alive_key] . '</dt>';
		if ($alive_file) {
			$alive_name = $alive_file->filename;
			$src = file_create_url($alive_file->uri);
			$mu .= "<dd><img src=\"$src\" width=\"auto\" height=\"64\"> $alive_name</dd></dl>";
		} else {
			$mu .= '<dd>No image set.</dd></dl>';
		}

		$_form = array(
			'#type' => 'fieldset',
			'#title' => $labels['_settings'][$field_base],
		);

		$_form[$alive_key] = array(
			'#type' => 'markup',
			'#markup' => $mu,
		);

		$_form[$file_key] = array(
			'#type' => 'file',
		);

		return $_form;
	}

	/**
	 *	Initializes the project themes' visuals.
	 */
	protected function _visages() {
		global $base_url;
		foreach ($this->themes as $theme) {
			$settings = variable_get('theme_' . $theme . '_settings', array());
			$theme_path = drupal_get_path('theme', $theme);
			$default = $base_url . '/' . $theme_path . '/logo_smart.png';
			$settings['oa_logo_smart'] = $default;
			variable_set('theme_' . $theme . '_settings', $settings);
		}
	}

	/**
	 *	Provides wordy array for presetting options of Views view.
	 */
	public function tabler_views_node($handle) {
		$table = 'node';
		if (strpos($handle, 'field_') === 0) {
			$table = 'field_data_' . $handle;
		}
		return array(
			'id' => $handle,
			'table' => $table,
			'field' => $handle,
		);
	}

//[EOC]
}
