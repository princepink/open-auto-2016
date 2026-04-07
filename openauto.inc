<?php

/**
 *	OaXpress
 *	HTML rendering engine for OpenAuto themes.
 */
class OaXpress {

	// Constances

	const GRAND_WIDTH = 1024;
	const GIST_LENGTH = 144;

	// Properties

	public $nl = "\n";


	// Constructor

	public function __construct() {
#		$this->nl = "\n";
		$this->fielders = array(
			'text', 
			'search', 
			'tel', 
			'url', 
			'email', 
			'password', 
			'datetime', 
			'month', 
			'week', 
			'time', 
			'datetime-local', 
			'number',
		);
		$this->dir = __DIR__;
		$this->theme_xtra_vis = array(
			'logo_smart',
			'keyvis',
		);
	}

	// Methods

	/**
	 *	Marks up per element.
	 *
	 *	@arg	$element	(array)	The keys are - 'tag' (str), 'attributes' (array), and 'content' (str). 
	 *	@arg	$terminator	(bool) Terminate with tailing new line or not.
	 *	@arg	$burger	(bool) The content takes other new line from the tag or not.
	 */
	protected function _markup($element, $terminator = true, $burger = false, $declare = false) {
		$lmnt = (object) $element;
		$nl = $burger ? $this->nl : null;
		$id = empty($lmnt->attributes['id']) ? null : $lmnt->attributes['id'];
		$html = "<$lmnt->tag";
		if (!empty($lmnt->attributes)) {
			foreach ($lmnt->attributes as $attr => $val) {
				if (is_array($val)) {
					$val = implode(' ', $val);
				}
				if (!empty($val)) {
					$html .= " $attr=\"$val\"";
				}
			}
		}
		$html .= ">$nl$lmnt->content</$lmnt->tag>";
		$html .= $declare && $id ? "<!--//#$id-->$nl" : null;
		$html .= $terminator ? $this->nl : null;
		return $html;
	}

	public function markup($element, $terminator = true, $burger = false, $declare = false) {
		return $this->_markup($element, $terminator, $burger, $declare);
	}

	/**
	 *	Cleans Drupal elements up.
	 */
	protected function _wiper($elements) {
		$lmnts = array();
		foreach ($elements as $key => $element) {
			if (is_int($key) && is_array($element)) {		// clean elements up
				$lmnts[$key] = $element;
			}
		}
		return $lmnts;
	}

	public function wiper($elements) {
		return $this->_wiper($elements);
	}

	/**
	 *	Makes stable URI.
	 */
	protected function _winker($path) {
	#	$oa = new OpenAuto();
		$uri = $path == '/' ? '' : '/';
		$alias = drupal_lookup_path('alias', $path);
		$uri .= $alias ? $alias : $path;
		return $uri;
	}

	public function winker($path) {
		return $this->_winker($path);
	}

	/**
	 *	Renders a block.
	 */
	public function block_renderer($elements) {
		$prefix = '_mark_';
		$module = $elements['#block']->module;
		$delta = $elements['#block']->delta;
		$meth_mod = $prefix . $module;
		$meth_dlt = $meth_mod . '_' . $delta;
		if (method_exists($this, $meth_dlt)) {
			$method = $meth_dlt;
		} elseif (method_exists($this, $meth_mod)) {
			$method = $meth_mod;
		} else {
			$method = '_mark_block';
		}
		$this->$method($elements);
	}

	/**
	 *	Returns exclusive markup method if exist, else false.
	 */
	public function extra_markup($block) {
		$method = false;
		$prefix = '_mark_';
		$module = $block->module;
		$delta = $block->delta;
		$meth_mod = $prefix . $module;
		$meth_dlt = $meth_mod . '_' . $delta;
		if (method_exists($this, $meth_dlt)) {
			$method = $meth_dlt;
		} elseif (method_exists($this, $meth_mod)) {
			$method = $meth_mod;
		}
		return $method;
	}

	public function g($name, $default = null) {
		$oa = new OpenAuto();
		return $oa->g($name, $default);
	}

	public function sany($string) {
		$oa = new OpenAuto();
		return $oa->sany($string);
	}

	public function do_trans() {
		$oa = new OpenAuto();
		return $oa->do_trans();
	}

	public function _dev($path) {
		$props = explode('/', $path);
		$type = reset($props);
		$id = intval(end($props));

		switch ($type) {
			case 'taxonomy':
				$obj = taxonomy_term_load($id);
				break;
			case 'node':
				$obj = node_load($id);
				break;
		}
		echo '<pre>p: ';
		print_r($obj);
		echo '</pre>';
	}

	/**
	 *	Provides block enclosure object
	 */
	public function doubler($args = array(), $type = 'in') {
		$tag = isset($args['tag']) ? $args['tag'] : 'div';
		$attrs = array();
		$attribute = '';
		if (isset($args['attrs'])) {
			$attrs += $args['attrs'];
		}
		$attrs['class'][] = 'doubler';
		foreach ($attrs as $key => $val) {
			if (is_array($val)) {
				$value = implode(' ', $val);
			} else {
				$value = $val;
			}
			$attribute .= " $key=\"$value\"";
		}
		$doubler = array(
			'type' => $type,
			'open' => "<$tag$attribute>",
			'close' => "</$tag>",
		);

		return (object) $doubler;
	}

	/**
	 *	Detects and returns theme default images as core relative path.
	 */
	public function theme_xtra_dfaults($theme = null) {
		$vis = $this->theme_xtra_vis;
		$ni_id = variable_get('oa_noimage', 1);
		$ni_file = file_load($ni_id);
		foreach ($vis as $vi) {
			$defaults[$vi] = $this->root2core_relpath(drupal_realpath($ni_file->uri));
		}
		if (!$theme) {
			$theme = variable_get('theme_default');
		}
		$images_dir = drupal_get_path('theme', $theme) . '/images/';
		$scans = scandir($images_dir);
		foreach ($scans as $scan) {
			$info = pathinfo($scan);
			if (in_array($info['filename'], $vis)) {
				$defaults[$info['filename']] = $images_dir . $info['basename'];
			}
		}

		return $defaults;
	}

	public function root2core_relpath($root_path) {
		return str_replace(DRUPAL_ROOT . '/', '', $root_path);
	}

	public function theming_init() {
		// initialize default images
		$vis = $this->theme_xtra_vis;
		$theme = variable_get('theme_default');
		foreach ($vis as $vi) {
			$uri_hand = 'oa_' . $vi;
			$def_hand = 'oa_default_' . $vi;
			$use_default = theme_get_setting($def_hand, $theme);
			$file_uri = theme_get_setting($uri_hand, $theme);
			if ($use_default && empty($file_uri)) {
				$var_hand = 'theme_' . $theme . '_settings';
				$defaults = $this->theme_xtra_dfaults($theme);
				$settings = variable_get($var_hand, array());
				$settings[$uri_hand] = file_create_url($defaults[$vi]);
				variable_set($var_hand, $settings);
			}
		}
	}

	public function gisten($markup) {
		$markup = strip_tags($markup);
		$width = mb_strwidth($markup);
		if ($width > self::GIST_LENGTH) {
			$markup = mb_strimwidth($markup, 0, self::GIST_LENGTH - 2, ' &hellip;');
		}
		return $markup;
	}

	public function is_node() {
		$answer = false;
		$obj = menu_get_object();
		if (is_object($obj)) {
			if (isset($obj->nid)) {
				$answer = true;
			}
		}
		return $answer;
	}

	public function is_flow($node_type) {
		$oanod = new OaNod();
		return $oanod->is_flow($node_type);
	}

	public function ini($class) {
		$obj = new $class();
		return $obj->ini;
	}

	public function node_publisher($ts, $updated = false, $detailed = false) {
		$oanod = new OaNod();
		$label = $updated ? t('Updated') : t('Published');

		$date['tag'] = 'time';
		$date['content'] = $detailed ? format_date($ts, 'oa_detailed') : format_date($ts, 'oa_standard');
		$date['attributes']['datetime'] = date('c', $ts);

		$dater['tag'] = 'dd';
		$dater['content'] = $this->_markup($date, false);

		$labeler['tag'] = 'dt';
#		$labeler['content'] = '<span>' . $this->g('fields:published', 'Published') . '</span>';
		$labeler['content'] = "<span>$label</span>";

		$folder['tag'] = 'dl';
		$folder['content'] = $this->_markup($labeler) . $this->_markup($dater);
		$folder['attributes']['class'][] = $updated ? 'upd' : 'pub';
		$folder['attributes']['class'][] = 'node-data';
		return $this->_markup($folder, false, true, true);
	}

	public function node_builder($folder, $view_mode, $elements) {
		$mu = null;
		foreach ($elements as $element) {
			$mu .= $element ? $element . "\n" : null;
		}
		if ($view_mode == 'full') {
			$mu = "<$folder>\n$mu</$folder>\n";
		}
		echo $mu;
	}

	public function node_primal($node_type) {
		$oanod = new OaNod();
		return isset($oanod->ini['primals'][$node_type]) ? 'field_' . key($oanod->ini['primals'][$node_type]) : null;
	}

	public function is_primal($node_type, $field) {
		$oanod = new OaNod();
		return $this->node_primal($node_type) == $field ? true : false;
#		return isset($oanod->ini['primals'][$node_type]) && $oanod->ini['primals'][$node_type] == $field ? true : false;
	}

	/**
	 *	Checks if current page is listing of node type who has visage.
	 */
	public function is_nailist() {
		$is_nailist = false;
		$vis_nodes = field_info_field('field_visage')['bundles']['node'];		// an array of nodes who has visage
		$path_args = explode('/', current_path());
		if (count($path_args) == 1 && in_array($path_args[0], $vis_nodes)) {
			$is_nailist = true;
		}
		return $is_nailist;
	}

	/**
	 *	Returns Views View Page path from passed Views object.
	 */
	public function vvpath($views_view) {
		return isset($views_view->display['page']->display_options['path']) ? $views_view->display['page']->display_options['path'] : null;
	}

	/**
	 *	Provides marked up anchor to given node type's archive (Views) page.
	 *
	 *	@prop	$type	(str.) node_type machine name
	 */
	public function shuttle_nta($type) {
		global $language;
		$views_view = views_get_view($type);
		$views_path = $this->vvpath($views_view);
		$views_uri = url($views_path, array('language' => $language));
		$views_title = $this->g("views:$type:default:title", $views_view->display['default']->display_options['title']);
		return "<a href=\"$views_uri\">$views_title</a>";
	}

	public function noarcs() {
		$oanod = new OaNod();
		return $oanod->noarcs;
	}

//[EOC]
}