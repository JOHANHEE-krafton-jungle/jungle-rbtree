#include "rbtree.h"
#include <stdlib.h>

void left_rotation(rbtree *t, node_t *p) {
  node_t *tmp = p->right;

  // 1. tmp의 왼쪽 서브트리를 p의 오른쪽으로 옮김
  p->right = tmp->left;
  if (tmp->left != t->nil) {
      tmp->left->parent = p;
  }

  // 2. tmp의 부모를 p의 부모로 설정
  tmp->parent = p->parent;

  // 3. p의 부모가 tmp 가리키도록 설정
  if (p->parent == t->nil) { // p가 루트였을 경우
      t->root = tmp;
  } else if (p == p->parent->left) { // p가 왼쪽 자식이었을 경우
      p->parent->left = tmp;
  } else { // p가 오른쪽 자식이었을 경우
      p->parent->right = tmp;
  }

  // 4. p를 c의 왼쪽 자식으로 설정
  tmp->left = p;
  p->parent = tmp;
}

void right_rotation(rbtree *t, node_t *p) {
  node_t *tmp = p->left;

  p->left = tmp->right;
  if (tmp->right != t->nil) {
    tmp->right->parent = p;
  }

  tmp->parent = p->parent;

  if (p->parent == t->nil) {
    t->root = tmp;
  } else if (p == p->parent->left) {
    p->parent->left = tmp;
  } else {
    p->parent->right = tmp;
  }

  tmp->right = p;
  p->parent = tmp;
}

rbtree *new_rbtree(void) {
  rbtree *p = (rbtree *)calloc(1, sizeof(rbtree));
  // TODO: initialize struct if needed

  p->nil = (node_t *)calloc(1, sizeof(node_t));
  p->nil->color = RBTREE_BLACK;
  p->nil->parent = p->nil;
  p->nil->left = p->nil;
  p->nil->right = p->nil;
  
  p->root = p->nil;
  return p;
}

void post_order_recursive(rbtree *t, node_t *node) {
  if (node == t->nil) {
    return;
  }

  post_order_recursive(t, node->left);
  post_order_recursive(t, node->right);
  free(node);
}

void delete_rbtree(rbtree *t) {
  // TODO: reclaim the tree nodes's memory
  if (t == NULL) {
    return ;
  }

  post_order_recursive(t, t->root);
  free(t->nil);
  free(t);
}

node_t *rbtree_insert(rbtree *t, const key_t key) {
  // TODO: implement insert
  /*
  1. 일단 key 값으로 트리 내에서 자기 자리 찾기
  2. 빨간색 노드로 만든 다음에 삽입하기
  3. 규칙 위반했는지 확인하기
  4. 위반했으면, 적절하게 처리하기
  */

  node_t *currNode = t->root, *parentNode = t->nil;
  
  while (currNode != t->nil) {
    parentNode = currNode;

    if (currNode->key > key) {
      currNode = currNode->left;
    } else {
      currNode = currNode->right;
    }
  }

  currNode = (node_t *)malloc(sizeof(node_t));
  currNode->color = RBTREE_RED;
  currNode->key = key;
  currNode->parent = parentNode;
  currNode->left = t->nil;
  currNode->right = t->nil;

  if (t->root == t->nil) { // 현재 노드가 루트 노드인 경우
    currNode->color = RBTREE_BLACK;
    t->root = currNode;
    return t->root;
  }

  if (currNode->key < currNode->parent->key) {
    currNode->parent->left = currNode;
  } else {
    currNode->parent->right = currNode;
  }

  if (currNode->parent->parent == t->nil) { // 조부모 노드가 없는 경우 (부모 노드가 루트인 경우)    
    return t->root;
  }

  // 삽입까지 끝냈고, 규칙 검사 단계
  while (currNode->parent->color == RBTREE_RED) {
    if (currNode->parent->parent->left == currNode->parent) { // 부모 노드가 조부모 노드의 왼쪽 자식일 경우
      node_t *uncleNode = currNode->parent->parent->right;

      if (currNode->parent->color == RBTREE_RED && uncleNode->color == RBTREE_RED) { // 부모도 레드, 삼촌도 레드
        currNode->parent->color = RBTREE_BLACK;
        uncleNode->color = RBTREE_BLACK;
        currNode->parent->parent->color = RBTREE_RED;

        currNode = currNode->parent->parent; // 포인터 이동
      } else { // 부모가 레드, 삼촌은 블랙
        if (currNode->parent->right == currNode) { // 자식이 부모의 오른쪽 자식
          currNode = currNode->parent;
          left_rotation(t, currNode);
        }
        // 자식이 부모의 왼쪽 자식
        currNode->parent->color = RBTREE_BLACK;
        currNode->parent->parent->color = RBTREE_RED;

        right_rotation(t, currNode->parent->parent);
      }
    } else { // 부모 노드가 조부모 노드의 오른쪽 자식일 경우
      node_t *uncleNode = currNode->parent->parent->left;

      if (currNode->parent->color == RBTREE_RED && uncleNode->color == RBTREE_RED) { // 부모도 레드, 삼촌도 레드
        currNode->parent->color = RBTREE_BLACK;
        uncleNode->color = RBTREE_BLACK;
        currNode->parent->parent->color = RBTREE_RED;

        currNode = currNode->parent->parent; // 포인터 이동
      } else { // 부모가 레드, 삼촌은 블랙
        if (currNode->parent->left == currNode) { // 자식이 부모의 왼쪽 자식
          currNode = currNode->parent;
          right_rotation(t, currNode);
        }
        // 자식이 부모의 왼쪽 자식
        currNode->parent->color = RBTREE_BLACK;
        currNode->parent->parent->color = RBTREE_RED;

        left_rotation(t, currNode->parent->parent);
      }
    }
  }

  t->root->color = RBTREE_BLACK;
  return t->root;
}

node_t *rbtree_find(const rbtree *t, const key_t key) {
  // TODO: implement find

  node_t *currNode = t->root;

  while (currNode != t->nil) {
    if (currNode->key == key) {
      return currNode;
    } else if (currNode->key > key) {
      currNode = currNode->left;
    } else {
      currNode = currNode->right;
    }
  }

  return NULL;
}

node_t *rbtree_min(const rbtree *t) {
  // TODO: implement find
  if (t->root == t->nil) {
    return t->nil;
  }


  node_t *currNode = t->root;
  while (currNode->left != t->nil) {
    currNode = currNode->left;
  }
  return currNode;
}

node_t *rbtree_max(const rbtree *t) {
  // TODO: implement find
  if (t->root == t->nil) {
    return t->nil;
  }

  node_t *currNode = t->root;
  while (currNode->right != t->nil) {
    currNode = currNode->right;
  }
  return currNode;
}

int rbtree_erase(rbtree *t, node_t *p) {
  // TODO: implement erase
  /*
  1. 자식 개수에 따라 삭제 작업 실시한 뒤, 삭제되는 노드 (successorNode) 저장하기
  2. 삭제되는 노드와 대체되는 노드의 색깔에 따라 처리하기
  */
 
  node_t *deletedNode, *replacementNode;

  if (p->left != t->nil && p->right != t->nil) {
    node_t *tmpNode = p->right;

    while (tmpNode->left != t->nil) {
      tmpNode = tmpNode->left;
    }

    p->key = tmpNode->key;
    deletedNode = tmpNode;
  } else {
    deletedNode = p;
  }

  // 삭제되는 노드랑 삭제되는 노드 자식 선택했고요 (삭제되는 노드의 자식은 0개 또는 1개일 수밖에 없음)
  if (deletedNode->parent->left == deletedNode) { // 삭제되는 노드가 부모의 왼쪽 자식인 경우
    if (deletedNode->left != t->nil) { // 왼쪽 자식이 대체하는 경우
      replacementNode = deletedNode->left;
      deletedNode->parent->left = replacementNode;
      replacementNode->parent = deletedNode->parent;                                                                                    
    } else if (deletedNode->right != t->nil) { // 오른쪽 자식이 대체하는 경우
      replacementNode = deletedNode->right;
      deletedNode->parent->left = replacementNode;
      replacementNode->parent = deletedNode->parent;
    } else { // 자식이 없어서, t.nil이 대체하는 경우
      replacementNode = t->nil;
      deletedNode->parent->left = t->nil;
      replacementNode->parent = deletedNode->parent;
    }
  } else if (deletedNode->parent->right == deletedNode) { // 삭제되는 노드가 부모의 오른쪽 자식인 경우
    if (deletedNode->left != t->nil) { // 왼쪽 자식이 대체하는 경우
      replacementNode = deletedNode->left;
      deletedNode->parent->right = replacementNode;
      replacementNode->parent = deletedNode->parent;                                                                                    
    } else if (deletedNode->right != t->nil) { // 오른쪽 자식이 대체하는 경우
      replacementNode = deletedNode->right;
      deletedNode->parent->right = replacementNode;
      replacementNode->parent = deletedNode->parent;
    } else { // 자식이 없어서, t.nil이 대체하는 경우
      replacementNode = t->nil;
      deletedNode->parent->right = t->nil;
      replacementNode->parent = deletedNode->parent;
    }
  } else { // 루트인 경우
    if (deletedNode->left != t->nil) {
      replacementNode = deletedNode->left;
      replacementNode->parent = t->nil;
      t->root = replacementNode;
    } else if (deletedNode->right != t->nil) {
      replacementNode = deletedNode->right;
      replacementNode->parent = t->nil;
      t->root = replacementNode;
    } else {
      replacementNode = t->nil;
      replacementNode->parent = t->nil;
      t->root = t->nil;
      free(deletedNode);
      return 0;
    }
  }

  // 삭제 완료한 상태, deletedNode = 연결 끊긴 물리적으로 삭제되는 노드, replacementNode = deletedNode의 자리를 대체한 노드

  if (deletedNode->color == RBTREE_BLACK) {
    if (replacementNode->color == RBTREE_RED) { 
      // 대체하는 노드가 레드
      replacementNode->color = RBTREE_BLACK;
    } else if (replacementNode->color == RBTREE_BLACK) {
      // 대체하는 노드가 블랙 -> 이중 블랙 문제
      while (replacementNode != t->root && replacementNode->color == RBTREE_BLACK) {
        if (replacementNode->parent->left == replacementNode) { // 대체하는 노드가 부모의 왼쪽 자식일 때
          node_t *brotherNode = replacementNode->parent->right;

          if (brotherNode->color == RBTREE_RED) { 
            // 이중 흑색 노드의 형제가 레드인 경우
            replacementNode->parent->color = RBTREE_RED;
            brotherNode->color = RBTREE_BLACK;
            left_rotation(t, replacementNode->parent);
            brotherNode = replacementNode->parent->right;
          } 

          // 이중 흑색 노드의 형제가 블랙인 경우
          if (brotherNode->left->color == RBTREE_BLACK && brotherNode->right->color == RBTREE_BLACK) { 
            // 형제 노드의 자식들이 모두 블랙인 경우
            brotherNode->color = RBTREE_RED;
            replacementNode = replacementNode->parent;
          } else {
            // 형제 노드의 자식 중에 레드가 있는 경우
            if (brotherNode->left->color == RBTREE_RED && brotherNode->right->color == RBTREE_BLACK) { 
            // 형제 노드의 왼쪽 자식이 레드, 오른쪽 자식이 블랙인 경우
              brotherNode->left->color = RBTREE_BLACK;
              brotherNode->color = RBTREE_RED;
              right_rotation(t, brotherNode);
              brotherNode = replacementNode->parent->right;
            }
            brotherNode->color = replacementNode->parent->color;
            replacementNode->parent->color = RBTREE_BLACK;
            brotherNode->right->color = RBTREE_BLACK;
            left_rotation(t, replacementNode->parent);

            replacementNode = t->root;
          } 
        } else { // 대체하는 노드가 부모의 오른쪽 자식일 때
          node_t *brotherNode = replacementNode->parent->left;

          if (brotherNode->color == RBTREE_RED) { 
            // 이중 흑색 노드의 형제가 레드인 경우
            replacementNode->parent->color = RBTREE_RED;
            brotherNode->color = RBTREE_BLACK;
            right_rotation(t, replacementNode->parent);
            brotherNode = replacementNode->parent->left;
          } 
          // 이중 흑색 노드의 형제가 블랙인 경우
          if (brotherNode->left->color == RBTREE_BLACK && brotherNode->right->color == RBTREE_BLACK) { 
            // 형제 노드의 자식들이 모두 블랙인 경우
            brotherNode->color = RBTREE_RED;
            replacementNode = replacementNode->parent;
          } else {
            // 형제 노드의 자식 중 레드가 있는 경우
            if (brotherNode->left->color == RBTREE_BLACK && brotherNode->right->color == RBTREE_RED) { 
            // 형제 노드의 왼쪽 자식이 블랙, 오른쪽 자식이 레드인 경우
              brotherNode->right->color = RBTREE_BLACK;
              brotherNode->color = RBTREE_RED;
              left_rotation(t, brotherNode);
              brotherNode = replacementNode->parent->left;
            } 

            // 형제 노드의 왼쪽 자식의 색깔이 레드인 경우
            brotherNode->color = replacementNode->parent->color;
            replacementNode->parent->color = RBTREE_BLACK;
            brotherNode->left->color = RBTREE_BLACK;
            right_rotation(t, replacementNode->parent);

            replacementNode = t->root;
          }
        }        
      }
    }

  }

  free(deletedNode);
  replacementNode->color = RBTREE_BLACK;
  return 0;
}

// 실제 작업을 수행할 헬퍼 함수
int inorder_recursive(node_t *node, node_t *nil, key_t *arr, int i, const size_t n) {
    if (node == nil || i >= n) {
        return i;
    }

    i = inorder_recursive(node->left, nil, arr, i, n);

    if (i >= n) {
      return i;
    }

    arr[i++] = node->key;
    i = inorder_recursive(node->right, nil, arr, i, n);
    
    return i;
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n) {
    inorder_recursive(t->root, t->nil, arr, 0, n);
    return 0;
}