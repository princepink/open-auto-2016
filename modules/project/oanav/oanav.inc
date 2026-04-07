<?php

/**
 *	OaNav
 */
class OaNav extends OpenAuto {

	// Constances

	const PIN = 'oanav';		// programme identification name

	// Properties

	// Constructor

	public function __construct() {
		parent::__construct();
		$this->ini = $this->presets(self::PIN);
		$this->ml_nodes = $this->_node_linkees();
	}

	// Methods

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
		$this->navs_builder();
		$this->node_menus_enabler();
	}

	/**
	 *	fired on profile setup process
	 */
	public function setupper() {
		$this->links_register();
	}

	/**
	 *	Prepares nodes whom be linked in navigation.
	 */
	private function _node_linkees() {
		$linkees = array();
		$_menus = $this->ini['menus'];
		foreach ($_menus as $_menu_name) {
			if (!isset($this->ini[$_menu_name])) {
				continue;
			}
			$mlinks = $this->ini[$_menu_name];
			foreach ($mlinks as $nice => $context) {
				$contxs = explode(':', $context);
				if ($contxs[0] != 'node') {
					continue;
				}
				$linkees[$contxs[1] . ':' . $nice][] = $_menu_name;
			}
		}
		return $linkees;
	}

	/**
	 *	Builds navigations.
	 */
	public function navs_builder() {
		$_menus = $this->ini['menus'];
		$_titles = $this->ini['labels']['_menus'];
		$_descs = $this->ini['descriptions'];
		foreach ($_menus as $_menu_name) {
			// register menus
			$menu = array(
				'menu_name' => $_menu_name,
				'title' => isset($_titles[$_menu_name]) ? $_titles[$_menu_name] : $_menu_name,
				'description' => empty($_descs[$_menu_name]) ? null : $_descs[$_menu_name],
				'module' => 'oanav',
			);
			menu_save($menu);
		}
	}

	public function links_register() {
		$_menus = $this->ini['menus'];
		foreach ($_menus as $_menu_name) {
			// register menu links
			$links = isset($this->ini[$_menu_name]) ? $this->ini[$_menu_name] : array();
			if (is_array($links) && !empty($links)) {
				$this->_reg_mlinks($_menu_name, $links);
			}
		}
	}

	/**
	 *	Registers navigation links for a menu.
	 */
	private function _reg_mlinks($menu_name, $menu_links) {
		$items = array();
		$i = -40;
		foreach ($menu_links as $nice => $context) {
			$_item = array();		// init
			$contxs = explode(':', $context);
			switch ($contxs[0]) {
				case 'node':
					// links for reserved nodes ara unprovidable in this phase.
					// they'll be cared by node_mlinks(), afterward.
					break;
				case 'term':
					$oatax = new OaTax();
					$labels = $oatax->ini['labels']['_terms'];
					$name = isset($labels[$nice]) ? $labels[$nice] : $nice;
					$vocabulary = isset($contxs[1]) ? $contxs[1] : null;
					$_terms = taxonomy_get_term_by_name($name, $vocabulary);
					if (empty($_terms)) {
						break;
					}
					$term = array_shift($_terms);
					if ($term) {
						$_item += array(
							'link_path' => 'taxonomy/term/' . $term->tid,
							'link_title' => $term->name,
							'module' => 'oatax',
						);
					}
					break;
				case 'view':
					$view = views_get_view($nice);
					if (is_object($view)) {
						$_item += array(
							'link_path' => $view->display['page']->display_options['path'],
							'link_title' => $view->display['default']->display_options['title'],
							'module' => 'oavis',
						);
					}
					break;
				case 'home':
					$_item += array(
						'link_path' => '<front>',
						'link_title' => $this->ini['labels']['_links']['home'],
						'module' => 'oanav',
					);
					break;
			}
			if (empty($_item)) {
				continue;
			}
			$_item['weight'] = $i++;
			if (isset($contxs[2]) && $contxs[2] == 'x') {
				$_item['hidden'] = 1;
			}
			$items[] = $_item;
		}
		if (empty($items)) {
			return;
		}
		foreach ($items as $item) {
			$item['menu_name'] = $menu_name;
			menu_link_save($item);
			menu_cache_clear_all();
		}
	}

	/**
	 *	Registers navigation links to the reserved node contents.
	 *	fired by OaNod::setupper().
	 */
	public function node_mlinks() {
		$_menus = $this->ini['menus'];
		foreach ($_menus as $_menu_name) {
			if (!isset($this->ini[$_menu_name])) {
				continue;
			}
			$mlinks = $this->ini[$_menu_name];
			$i = -40;
			foreach ($mlinks as $nice => $context) {
				$contxs = explode(':', $context);
				if ($contxs[0] != 'node') {
					continue;
				}
				$alias = $contxs[1] . '/' . $nice;
				$nid = $this->path2id(drupal_lookup_path('source', $alias));
				$node = node_load($nid);

				$item = array(
					'link_path' => 'node/' . $nid,
					'link_title' => $node->title,
					'menu_name' => $_menu_name,
					'module' => 'oanod',
					'weight' => $i++,
				);
				if (isset($contxs[2]) && $contxs[2] == 'x') {
					$item['hidden'] = 1;
				}
				menu_link_save($item);
				menu_cache_clear_all();

			}
		}
	}

	/**
	 *	Enables menus for node types.
	 */
	public function node_menus_enabler() {
		$node_ini = $this->presets('oanod');
		$node_menus = isset($node_ini['menus']) ? $node_ini['menus'] : array();
		foreach ($node_menus as $type => $menus) {
			if (is_array($menus) && !empty($menus)) {
				variable_set("menu_options_$type", $menus);
			}
		}
	}

	/**
	 *	Renders navigation block.
	 */
	public function navigator($raw_cont, $block) {
		$is_global = false;
		$args = array();
		$nav_id = $block->delta;
		$burger = '<button id="burger" class="cork" tabindex="1" accesskey="m"><span>' . t('Menu') . '</span></button>' . "\n";

		switch ($nav_id) {
			case 'gna':
				$is_global = true;
				$args['classes'][] = 'bottle';
				break;
			case 'gnc':
				$is_global = true;
				$args['classes'][] = 'liner';
				$args['classes'][] = 'bottle';
				break;
			default:
				break;
		}
		$args['classes'][] = 'navigators';
		$lmnts = $this->_wiper($raw_cont);
		$mu = $is_global ? $burger : null;
		$mu .= $this->_listen($lmnts, $args);
		return $mu;
	}

	/**
	 *	Returns markuped navigation list.
	 */
	private function _listen($lmnts, $args = array()) {
		global $language;
		$do_trans = $this->do_trans();
		$types = node_type_get_types();
		$holder['tag'] = 'ul';
		if (!empty($args['classes'])) {
			$holder['attributes']['class'] = $args['classes'];
		}
		$holder['content'] = '';
		$stapler['tag'] = 'li';
		foreach ($lmnts as $lmnt) {
			$is_home = false;
			$link['tag'] = 'a';
			if ($lmnt['#href'] == '/' || $lmnt['#href'] == '<front>') {
				$lmnt['entity'] = isset($lmnt['entity']) ? $lmnt['entity'] : 'home';
				$is_home = true;
			}
			if (array_key_exists($lmnt['#href'], $types)) {
				$lmnt['entity'] = 'view';
			}
			if ($do_trans) {
				$glo = new OaGlo();
				$teds = $glo->g11n_navlink($lmnt);
				$href = $teds['href'];
			} else {
				$href = $this->lang_def != $language->language ? '/' . $language->language : '/';
				$href .= $is_home ? '' : drupal_get_path_alias($lmnt['#href']);
			}
			$nice = $this->alias2nice($href);
			if (!$nice) {
				$nice = $lmnt['entity'];
			}
			$title = $do_trans ? $this->sany($teds['title']) : $this->sany($lmnt['#title']);
			$link['content'] = $is_home ? "<span>$title</span>" : $title;
			$link['attributes']['href'] = $href;
			$link['attributes']['title'] = $title;
			$stapler['attributes']['class'] = isset($lmnt['classes']) ? $lmnt['classes'] : array();
			$stapler['attributes']['class'][] = $is_home ? 'home' : $nice;
			if (current_path() == $lmnt['#href'] || (drupal_is_front_page() && $is_home)) {
				$stapler['attributes']['class'][] = 'runner';
			}
			if (isset($lmnt['#original_link']['in_active_trail']) && $lmnt['#original_link']['in_active_trail']) {
				$stapler['attributes']['class'][] = 'track';
			}
			$stapler['content'] = $this->_markup($link, false);
			if (isset($lmnt['children'])) {
				$kids = $this->_listen($lmnt['children']);
				$stapler['content'] .= "\n" . $kids;
			}
			$holder['content'] .= $this->_markup($stapler);
		}
		return $this->_markup($holder, true, true);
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

	public function crumber($path) {
		$nav_id = 'crumber';
		$args['classes'][] = 'liner';
		$tid = 0;
		$terminate = false;
		$ancs = array();
		$props = explode('/', $path);
		$_type = reset($props);
		$_id = intval(end($props));

		switch ($_type) {
			case 'taxonomy':
				$tid = $_id;
				break;
			case 'node':
				$node = node_load($_id);
				if (!$node) {
					return;
				}
				$term = $this->_axis($node);
			#	$node = $axis['node'];
			#	$term = $axis['term'];
				$tid = isset($term->tid) ? $term->tid : 0;
				break;
			default:
				$terminate = true;
				break;
		}
		// first one
		$lmnts = array(
			array(
				'#title' => t('Home'),
				'#href' => base_path(),
				'entity' => 'home',
			),
		);
		// serialize taxonomy terms
		if ($tid) {
			$ancs = taxonomy_get_parents_all($tid);		// this makes an array with the term itself, ordered descendent.
			$ancs = array_reverse($ancs);
			foreach ($ancs as $anc) {
				$lmnts[] = array(
					'#title' => $anc->name,
					'#href' => "taxonomy/term/$anc->tid",
					'entity' => 'taxonomy',
				);
			}
		}
		// set node-type archive
		if ($_type == 'node') {
			$oanod = new OaNod();
			$passings = $oanod->noarcs;
			if (!in_array($node->type, $passings)) {
				$view = views_get_view($node->type);
			#	dsm($view);
				$lmnts[] = array(
					'#title' => $view->display['default']->display_options['title'],
					'#href' => $node->type,
					'entity' => $node->type,
				);
			}
		}
		// set last one
		if ($_type != 'taxonomy') {
			$lmnts[] = array(
				'#title' => drupal_get_title(),
				'#href' => $path,
				'entity' => $_type,
			);
		}
		return $this->_listen($lmnts, $args);
	}

	public function lnb($path) {
		$nav_id = 'lnb';
		$tid = 0;
		$vid = 0;
		$term = new stdClass;
		$lmnts = array();
#		$ancs = array();
		$props = explode('/', $path);
		$_type = reset($props);
		$_id = intval(end($props));

		switch ($_type) {
			case 'taxonomy':
				$tid = $_id;
				$term = taxonomy_term_load($tid);
				$vid = $term->vid;
				break;
			case 'node':
				$node = node_load($_id);
				if (!$node) {
					return;
				}
				$term = $this->_axis($node)['term'];
				$tid = isset($term->tid) ? $term->tid : 0;
				$vid = $tid ? $term->vid : 0;
				break;
			default:
				// case node-type archive
				if (node_type_load($_type)) {
					$nod_ini = $this->presets('oanod');
					$vmn = isset($nod_ini['primals'][$_type]) ? key($nod_ini['primals'][$_type]) : null;
					$voc = $vmn ? taxonomy_vocabulary_machine_name_load($vmn) : false;
					$vid = $voc ? $voc->vid : 0;
				}
				break;
		}
		if (!$tid && !$vid) {
			return;
		}

#		$grands = array();
#		$children = array();
		// detect the root term of current page
		if ($tid) {
			$roots = taxonomy_get_parents_all($tid);
			$super = end($roots);
			$sp_tid = $super->tid;
		} else {
			$sp_tid = null;
		}

		// get all terms
		$tree = taxonomy_get_tree($vid);
		// filter
		foreach ($tree as $twig) {
			if ($twig->depth == 0) {
				$eggs = $this->_prego($twig);
				if ($twig->tid == $sp_tid) {
					$eggs['classes'][] = 'track';
				}
				$lmnts[] = $eggs;
			}
		}
		return $this->_listen($lmnts);
	}

	/**
	 *	Defines an axis of taxonomy for given node page.
	 *	To make local/positioning serial navigation.
	 *	Returns a pair of term object and node object.
	 */
	private function _axis($node) {
#dsm($node);
		$oanod = new OaNod();
		$node_ini = $this->presets('oanod');
		$voc = null;
		$term = new stdClass;
	#	$node = node_load($nid);
		$node_type = $node->type;
		// set axis for node type
		if (isset($oanod->ini['primals'][$node_type])) {
			$voc = key($oanod->ini['primals'][$node_type]);
	#		dsm($voc);
		}
/*
		switch ($node_type) {
			case 'service':
			case 'formality':
				$voc = 'services';
				break;
			case 'adminstration':
				$voc = 'administrations';
				break;
			case 'news':
				$voc = 'informations';
				break;
		}
*/
		// find axis term
		if ($voc) {
			$field_name = 'field_' . $voc;
			if (isset($node->{$field_name}['und'][0]['taxonomy_term'])) {
				$term = $node->{$field_name}['und'][0]['taxonomy_term'];
			}
		}
		// pack them
		$axis = array(
			'node' => $node,
			'term' => $term,
		);
		return $axis;
	}

	private function _prego($term) {
		$eggs = array(
			'#title' => $term->name,
			'#href' => "taxonomy/term/$term->tid",
		);
		$kids = taxonomy_get_children($term->tid, $term->vid);
		if (!empty($kids)) {
			$eggs['classes'][] = 'sprung';
		}
		foreach ($kids as $kid) {
			$eggs['children'][] = $this->_prego($kid);
		}
		return $eggs;
	}

}

?>